/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIOPROTO								*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : DevIOProtoInterf.h						*
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 01/07/02                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 01/07/02     |   V.00  |	BG 	 | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************/

#ifndef _DEVIOPROTOINTERF_H
	#define _DEVIOPROTOINTERF_H

#if !defined(_DEVIOPROTO_)
	#ifdef _DEVIOPROTO_DLL
		#define DEVIOPROTO
	#else
		#define DEVIOPROTO __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	DEVIOPROTO __declspec(dllexport) /* Fonctions exportées */
#endif

#include <devio.h>

#define MAX_PROTO 300
#define VALIDE_ADDRESS "ValideAddress"
#define VERSION "Version"
#define HELP "Help"
#define LANGUE "Langue"


typedef struct s_ProtoX
{
	HINSTANCE  hInstance;
	USHORT (FAR *ProtoVerifAdr_Ptr)(USHORT, PSZ);
	LPSTR (FAR *ProtoVersion_Ptr)(void);
	LPSTR (FAR *ProtoHelp_Ptr)(USHORT);
	void (FAR *ProtoLangue_Ptr)(USHORT);
	CHAR	achNomProto[MAX_PATH];
	BOOL	bUtilise;
}PROTOX, *PPROTOX;

// var globales
PROTOX stProtoX[MAX_PROTO];

// proto des fct
USHORT DevIOProtoChargementDLL(LPSTR pszNomProtoDLL);
USHORT DevIOProtoDechargementDLL(LPSTR pszNomProtoDLL);
USHORT DevIOProtoValideAddress(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAdr);
USHORT DevIOProtoHelp(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAide);
USHORT DevIOProtoVersion(LPSTR pszNomProtoDLL, LPSTR pszVersion);
USHORT DevIOProtoLangue(LPSTR pszNomProtoDLL, USHORT usIDLangue);

// prototypes des fct export en C
extern DEVIOPROTO  USHORT DevIOProtoCChargementDLL(LPSTR pszNomProtoDLL);
extern DEVIOPROTO  USHORT DevIOProtoCDechargementDLL(LPSTR pszNomProtoDLL);
extern DEVIOPROTO  USHORT DevIOProtoCValideAddress(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAdr);
extern DEVIOPROTO  USHORT DevIOProtoCHelp(LPSTR pszNomProtoDLL, USHORT usType, LPSTR pszAide);
extern DEVIOPROTO  USHORT DevIOProtoCVersion(LPSTR pszNomProtoDLL, LPSTR pszVersion);
extern DEVIOPROTO  USHORT DevIOProtoCLangue(LPSTR pszNomProtoDLL, USHORT usIDLangue);
#endif // _DEVIOPROTO_H
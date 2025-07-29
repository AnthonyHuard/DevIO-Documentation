/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : PROTOX									*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : ProtoX.h								*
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

#ifndef _PROTOX_H
	#define _PROTOX_H

#if !defined(_PROTOX_)
	#ifdef _PROTOX_DLL
		#define PROTOX
	#else
		#define PROTOX __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	PROTOX __declspec(dllexport) /* Fonctions exportées */
#endif

#include <Devio.h>
#include <DevioProto.h>


// prototypes des fct export en C
extern PROTOX USHORT ValideAddress(USHORT usType, LPSTR pszAdr);
extern PROTOX LPSTR Help(USHORT	usType);
extern PROTOX LPSTR  Version(void);
extern PROTOX void Langue(USHORT usIDLangue);

#endif // _PROTOX_H
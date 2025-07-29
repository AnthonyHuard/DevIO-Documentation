/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIOPROTO								*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : DevIOProto.h							*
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

#ifndef _DEVIOPROTO_H
	#define _DEVIOPROTO_H



// Lng max des messages 
// Attention si modification de la lng -> il faut modifier l'IHM DevioStudio en VB
#define MAX_LNG_MESS 255

// Lng max de la chaine version
// Attention si modification de la lng -> il faut modifier l'IHM DevioStudio en VB
#define MAX_LNG_VERSION 50

enum	DEVIO_RetourProto
	{
	DEVIO_RETOUR_OK,			// Retour OK
	DEVIO_RETOUR_ERRADR,
	DEVIO_RETOUR_ERRCHARGTDLL,			// Erreur de chargt de la DLL
	DEVIO_RETOUR_ERRFCTVERIFADR,		// Erreur de chargt de la fct verif adresse
	DEVIO_RETOUR_ERRFCTVERSION,			// Erreur de chgt de la fct Version
	DEVIO_RETOUR_ERRFCTHELP,			// Erreur de chgt de la fct Help
	DEVIO_RETOUR_ERRFCTLANGUE,
	DEVIO_RETOUR_ERRMAXPROTO,			// Erreur le nb Max de proto a ete atteint
	DEVIO_RETOUR_ERRINDNONTROUVE		// indice non trouve
	};

enum	DEVIO_IDLangue
	{
	ID_FR,			// Francais
	ID_GB,			// Anglais
	ID_D,			// Allemand
	ID_I,			// Italien
	ID_SP			// Espagnol
	}IDLANGUE;

#endif // _DEVIOPROTO_H
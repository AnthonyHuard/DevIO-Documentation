/******************************************************************************/
//
// NOM DU FICHIER: version.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'identification de la version de DEVIO
//	 5.00 = Version de la nouvelle génération (01/01/2000 jusqu'au 01/01/2002)
//			OPC DA revu en DLL
//			DDE    revu en DLL
//			LANGAGE en DLL
//			Apparition des Fichiers
//	 5.01 = (01/01/2002 jusqu'au 01/01/2003)
//          Apparition des routages
//			Apparition des inhibitions		
//   5.02 = (01/01/2003 jusqu'au 19/03/2003)
//			Apparition des status MODEM
//			Apparition des fonctions de gestion des connexions pour les interfaces canal
//			Apparition des IOCTRL
//	 5.03 = (19/03/2003 jusqu'au 19/03/2003)
//			Apparition des CONNEXION EQUIPEMENTS (au sens de l'interface équipement)
//	 5.06 = Apparition des taches, des groupes			
//			Apparition des fonctions de filtrages, listes ... / inhibitions
//			Apparition des liens pour les équations. 
//			Héritage des états des opérandes dans les résultats d'équation.
//			Héritage du status des équipements dans les infos.		
//	 5.08 = Apparition des courbes et abaques, des groupes de contextes, flag SNMP
//			Correctif cycle Write sur les données en BLOC 
//			Apparition du type d'object dans les buffer, dans l'identité 
//			Fonctions d'affichage écran dans le KIT, fonction automate et timer.
//			Bloc d'E/S mixtes (E, S, E/S). Canal TCPIP client et server.
//			Commande en ligne OPC et TCPIP
//			
//			041109 : ajout READ dans les commandes en ligne (ED)
//			050216 : Bug dans les algo : parcourt des extensions bloquant GetExtension() (ED)
//			050322 : Bug dans les Max ARRAY si valeur par défaut + API TCPIP EVENT
//			050324 : Autoconnexion des équipements (début)
//			050420 : UNSOLLICITED_WRITE (evenement.c et unsollicited.c
//	 5.09 = Modification de la taille des adresses de E/S (passage de 25 à 100)
//			051020 : passage en nom long possible, variables équipements, formules E/S
//					 nom APIRIC des IE et IC = <nomserver><nomIx)
//			060309 : Correctif nom longs + ajout noms longs OPC 
//			060920 : Datation à la source OPC, peridicité des historiques, traitement des
//					 records histos OPC et fichiers dans le serveur, taches d'acquisition.
//					 ajouts des infos _CNX_xx.
//			061113 : Correctif des changements d'états des ARRAY...
//					 Ajout de fonctions de LOG (KIT) + ajout traitement des Histos OPC DA pour ARRAY.
//					 Refonte des fonctions de connections / déconnexions (RTC : ETHERNET reste à voir)
//					 Préparation pour N dll d'archivage chargées dynamiquement (A tester).
//					 Possibilité de noms longs restreints, de type EQ:ES
//	
//	  6.00  070320   Ajout des informations internes au serveur pour pilotage par des clients OPC, DDE..
//			070326	 Déconnexion des équipements sur perte des IE ou IC...
//			070620	 Bug Histo pour des données unitaires
//	  7.00  071019   Auto découverte, programmes horaires, auto configuration	
//			071108	 Sémaphore pour arbitrage accès mémoire auto configuration...
//			071215	 RAZ des compteurs de polling équipement sur déconnexion et init
//					 Recalage des pointeurs bloc sur autoconfiguration
//					 Recalage des passports équipement associés aux canaux (FirstEquipement)
//					 Relance possible de DevIO si argument -WD x y
//				     IOCTRL_STATE à zéro au lieu de DISCONNECT.
//			080206   Correctifs statuts EQUIPEMENT_DISCONNECTION dans READ + LnkSend(DISCONNECT) vers IE
//					 Ajout de logs. (rev 2197)
//			080218	 Pas de correctifs significatifs. Générataion dans le but d'une livraison homogène.(rev 2223)
//			080520   Correcttif compteurs de connexions + évolution historiques d'alarmes (2368 branche HistoAlarmes)
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			30/06/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "Buildnum.h"

#define SECURE_REG_CLE                 HKEY_LOCAL_MACHINE
#define SECURE_REG_SOUS_CLE            "SOFTWARE"
#define SECURE_REG_SOUS_CLE_DATE       "KDA"

#define SECURE_REG_VALEUR_LICENCE      "LIC"
#define SECURE_REG_VALEUR_CLE          "CLE"
#define SECURE_REG_VALEUR_TEMPS_DEMO   "TDE"


_DEVIO_VERSION sDevIOVersion = {
	DEVIO_VERSION_MAJOR_N,			// Version  majeure 
	DEVIO_VERSION_MINOR_N,			//			mineure 
	PRODUCT_NAME, // nom
	DEVIO_SRV_ID_DEFAULT,		// description	
	DEVIO_PACK_NUMBER,			// pack number Année, mois, jour
	""
	};

#define NOM_PRODUIT			"DEVIO" // nom du produit pour clé de protection soft


#define VERSION_SERVEUROPC			"58" // version du serveur DEVIO en OPC
										// il est indépendant ds versions de l'api pour des raisons de comptabilité

/****F0**********************************************************************
*																			*
*   Nom Module/Sous Module : Secure										    *
*   Nom Fonction           : SecureLitLicence 								*
*																			*
*****************************************************************************
*																			*
*   Description  :	 Fonction retournant le numéro de licence lu dans la    *
*                     registry                                              *
*                   														*
*   Valeurs de retour :														*
*																			*
*   Parametres d'appel :													*
*																			*
*****F1**********************************************************************
*																			*
*   Pseudo code de la fonction :											*
*																			*
****F2***********************************************************************/
USHORT VersionSecureLitLicence (PSZ pszNumLicence)
{
	LONG     lRetour;
	HKEY     hHandleCle;
	CHAR     szSousCle[MAX_PATH+1];
	USHORT   usRet = SECURE_NOT_OK;
	ULONG ulTailleBuffer;

	// ouverture de la sous clé dans la registry où se trouvent le temps de démo 
	sprintf(szSousCle, "%s\\TECHNILOG\\%s", SECURE_REG_SOUS_CLE, NOM_PRODUIT);
	lRetour = RegOpenKeyEx ( SECURE_REG_CLE,
							 szSousCle,
							 0,
							 KEY_QUERY_VALUE,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		// la sous clé existe

		// Lecture du numéro de licence
		lRetour = RegQueryValueEx ( hHandleCle,
								    SECURE_REG_VALEUR_LICENCE,
								    NULL,
								    NULL,
								    pszNumLicence,
								    &ulTailleBuffer);


		if (lRetour == ERROR_SUCCESS)
      {
         usRet = SECURE_OK;
      }

	   RegCloseKey (hHandleCle);
   }

	return usRet;
}

/****F0**********************************************************************
*																			*
*   Nom Module/Sous Module : Secure										    *
*   Nom Fonction           : SecureLitClef 								    *
*																			*
*****************************************************************************
*																			*
*   Description  :	 Fonction retournant la clé lue dans la registry        *
*                   														*
*   Valeurs de retour :														*
*																			*
*   Parametres d'appel :													*
*																			*
*****F1**********************************************************************
*																			*
*   Pseudo code de la fonction :											*
*																			*
****F2***********************************************************************/
USHORT VersionSecureLitClef (PSZ pszNumClef)
{
	LONG     lRetour;
	HKEY     hHandleCle;
	CHAR     szSousCle[MAX_PATH+1];
	USHORT   usRet = SECURE_NOT_OK;
	ULONG ulTailleBuffer;

	// ouverture de la sous clé dans la registry où se trouvent le temps de démo 
	sprintf(szSousCle, "%s\\TECHNILOG\\%s", SECURE_REG_SOUS_CLE, NOM_PRODUIT);
	lRetour = RegOpenKeyEx ( SECURE_REG_CLE,
							 szSousCle,
							 0,
							 KEY_QUERY_VALUE,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		// la sous clé existe

		// Lecture de la clé (logicielle)
		lRetour = RegQueryValueEx ( hHandleCle,
								    SECURE_REG_VALEUR_CLE,
								    NULL,
								    NULL,
								    pszNumClef,
								    &ulTailleBuffer);


		if (lRetour == ERROR_SUCCESS)
		{
			usRet = SECURE_OK;
		}

		RegCloseKey (hHandleCle);
	}

	return usRet;
}

DEVIO_API USHORT DevIOGetVersion(_PDEVIO_VERSION pDevIOVersion)
{
USHORT usErreur = DEVIO_OK ;
CHAR   acLicence[MAX_PATH]= "";
CHAR   acCle[MAX_PATH]= "";
PCHAR  pchBranch = 0;
	
	// lecture de la licence
	VersionSecureLitLicence (acLicence);
	VersionSecureLitClef (acCle);

	pchBranch = strrchr(DEVIO_VERSION_URL, '/');

	sprintf(sDevIOVersion.achId," %s%s%s - Licence %s/%s ",DEVIO_SRV_ID_DEFAULT,
											pchBranch != 0 ? " - Branch " : "",
											pchBranch != 0 ? pchBranch+1 : "",
											acLicence,acCle);

	// retourner la structure version	
	*pDevIOVersion = sDevIOVersion;


return(usErreur);
}



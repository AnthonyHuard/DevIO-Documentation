//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       LAYERCLIENTTCPIP.h
//
//    DESCRIPTION :
//			Fichier entete du source LAYERCLIENTTCPIP
//
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 23/05/2002 Création.
//----------------------------------------------------------------------------

#ifndef _LAYERCLIENTTCPIP_H
	#define _LAYERCLIENTTCPIP_H

#define _LAYERCLIENTTCPIP_

#ifdef LAYERCLIENTTCPIP_EXPORTS
#define LAYERCLIENTTCPIP extern __declspec(dllexport)
#else
#define LAYERCLIENTTCPIP  __declspec(dllimport)
#endif

#define CHAINE_VIDE ""
//----------------------------------------------------------------------------
// Enum 
//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// Fonctions Exportees
//----------------------------------------------------------------------------

#define	MAX_RECV_LEN			128			// Taille maximum à recevoir
#define MAX_TRAME_LEN			65535		// Taille maximum d'une trame
#define DEFAULT_PORT			502			// Port par défaut

typedef struct _DevIoListEquip{
		// pour association des requêtes serveur, initialiser par l'IE UNI-TE
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	BOOL				bConnect;
}DEVIOLISTEQUIP, *PDEVIOLISTEQUIP;



#endif


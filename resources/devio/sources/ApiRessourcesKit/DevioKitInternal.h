/******************************************************************************/
//
// NOM DU FICHIER: KitInternal.h		
//								
//   COMMENTAIRES:				
//
//   Prototype et déclaration interne à la DLL du KIT DEVIO
//	
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE		04/02/2003
//
//	Produit déposé APP
//
/******************************************************************************/

#define DEVIO_SCREEN_MAX_CAR_LINE 512
#ifdef _DEBUG
#define DEVIO_SCREEN_LIGNES   9999
#else
#define DEVIO_SCREEN_LIGNES   500
#endif
#define DEVIO_SCREEN_COLONNES 150

extern BOOL bDevIOScreen;			// traces écran demandées.

extern UCHAR aucDevIOInternalName[DEVIO_NAME_LAYER+1] ; // Nom de l'interface 
extern DEVIO_KIT USHORT DevIOTranslateErreur(USHORT usDevioErreur);
extern VOID  DevIOScreenTTY(SHORT   sNbLigne,  SHORT   sNbColonne,  WORD    wAttribut,
                              LPSTR   lpstrTitre);

// nom du serveur
extern UCHAR pszDevIONameServeurKit[] ;

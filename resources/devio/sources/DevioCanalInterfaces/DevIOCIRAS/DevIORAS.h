/******************************************************************************/
//
// NOM DU FICHIER: DevIORAS.h			
//								
//   COMMENTAIRES:				
// 
//  include de déclaration commune aux fichiers C de l'interface DEVIO pour RAS
//  (Remote Acces Services)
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

extern USHORT DevIORasError2Status(INT iRasError,PBOOL pbTemporize);


typedef struct s_StrPing
{
	SOCKET sockRaw;	
	UCHAR pszCmd[50];
}STR_PING, *PSTR_PING;


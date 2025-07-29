#include <windows.h>
#include <string.h>
#include <stdio.h>

#include <snmp.h>

#include "devio.h"

#include "DevioManagerSnmp.h"


/***********************************************************************************
Helper DE creation d'un image du fichier DEVIO
***********************************************************************************/
PINI_LECTURE CreateMIBFileMapping(PSZ PathFileMIB)
{
HANDLE  hFichierIni  ;// Handle du fichier
    HANDLE  hFichierMappe;// Handle du fichier mappé en mémoire.
    PVOID   pvVue        ;// Vue du fichier en mémoire :
    DWORD   dwIdxLecture ;// Index de lecture
    DWORD   dwIdxEcriture;// Index d'écriture
    PCHAR   pchDonnees   ;// Données du fichier
    DWORD   dwValeur     ;// 
	PINI_LECTURE pFicCtxt=NULL;// Contexte de lecture du fichier:
	DWORD   dwErreur     ;
// Ouverture du fichier MIB.TXT :

	hFichierIni = CreateFile(PathFileMIB,
							 GENERIC_READ,
							 FILE_SHARE_READ,
							 NULL,
							 OPEN_EXISTING, 
        					 FILE_ATTRIBUTE_NORMAL,
        					 NULL);				
	
	if(hFichierIni != INVALID_HANDLE_VALUE)
    {
        // Le fichier d'initialisation a été ouvert :
        pFicCtxt = (PINI_LECTURE) SnmpUtilMemAlloc((ULONG)sizeof(INI_LECTURE));
        if(pFicCtxt != NULL)
        {
            // Mémorisation de la taille du fichier.
            pFicCtxt->dwTaille = GetFileSize(hFichierIni,&dwValeur);
		// Création d'un objet fichier mappé pour le fichier :
            hFichierMappe = CreateFileMapping(hFichierIni,
                                              NULL,
                                              PAGE_READONLY,
                                              0,
                                              0,
                                              NULL);
            if(hFichierMappe != NULL)
            {
                // Création d'une vue en mémoire
                pvVue = MapViewOfFile(hFichierMappe,
                                      FILE_MAP_READ	,0,0,0);
				if(pvVue != NULL)
				{
	                // Allocation d'un flot de caractère
	                pFicCtxt->pchVue = (PCHAR)SnmpUtilMemAlloc(pFicCtxt->dwTaille+1);
	                if(pFicCtxt->pchVue != NULL)
	                {
	                    pchDonnees   = (PCHAR)pvVue; 
	                    dwIdxLecture = 0;
	                    dwIdxEcriture= 0;

	                    // Extraction de tous les commentaires du fichier :
	                    while(dwIdxLecture < pFicCtxt->dwTaille )
	                    {
	                        if(pchDonnees[dwIdxLecture] == ';')
	                        {
	                            // C'est une ligne de commentaire :
	                            // on recherche la fin de ligne  
	                            while(pchDonnees[dwIdxLecture] != '\n')
	                            {
	                                dwIdxLecture++;
	                            }
	                            // Prise en compte du caractère '\r'
	                            dwIdxLecture++;
	                        }
	                        else
	                        {
	                            // C'est un caractère de donnée :
	                            pFicCtxt->pchVue[dwIdxEcriture] = 
	                                            pchDonnees[dwIdxLecture];
	                            dwIdxLecture++;
	                            dwIdxEcriture++;
	                        }
	                    }
                    
	                    // Fin de la vue :    
	                    pFicCtxt->pchVue[dwIdxEcriture++] = 0;
	                    pFicCtxt->dwTaille = dwIdxEcriture;

		                // Initialisation des données du contexte
		                pFicCtxt->dwIndexLecture = 0;
		                pFicCtxt->dwFinRubrique  = 0;
					}
				}
                else
                {
                    SnmpUtilMemFree(pFicCtxt);
                    pFicCtxt = NULL;
                }
		
                // On démappe la vue en mémoire.
                UnmapViewOfFile(pvVue);

                // Fermeture du fichier
                CloseHandle(hFichierIni);
                // Fermeture du fichier mappé en mémoire
                CloseHandle(hFichierMappe);
            }
            else
            {
                // Echec de la lecture des informations du fichier :
                CloseHandle(hFichierIni);
                SnmpUtilMemFree(pFicCtxt);
                pFicCtxt =  NULL;
            }
        }
        else
        {
            // Echec de l'allocation mémoire :
            CloseHandle(hFichierIni);
        }
    }
    else
    {
        dwErreur = GetLastError();
    }
	return(pFicCtxt);
}

/*----------------------------------------------------------------------------|
|	Helper recherche d'un caractère											  |																							
|----------------------------------------------------------------------------*/
BOOL    IniChercheCaractere(PINI_LECTURE        pFicIni,
                            CHAR                chCaractere,
                            DWORD               dwIndex,
                            PDWORD              pdwIndex)
{
BOOL    bTrouve = FALSE;// Valeur trouvée si TRUE.

    // Valeur retournée par défaut (fin vue) :
    *pdwIndex   = pFicIni->dwTaille - 1;
    if(dwIndex < *pdwIndex)
        {
        while(   (dwIndex  <  pFicIni->dwTaille )
               &&(bTrouve  == FALSE             ))
            {
            if(pFicIni->pchVue[dwIndex] == chCaractere)
                {
                // On a trouvé le caractère :
                *pdwIndex  = dwIndex;
                bTrouve    = TRUE;
                }
            else
                {
                // On passe au caractère suivant:
                dwIndex++;
                }
            }
        }
    return  bTrouve ;
}

/*----------------------------------------------------------------------------|
|	Helper recherche du Mnémonique											  |																							
|----------------------------------------------------------------------------*/
BOOL    IniChercheRubrique(PINI_LECTURE    pFicIni,
                                  PSZ             pszRubrique)
{
    BOOL    bTrouve = FALSE ;// True si rubrique trouvée :
    PCHAR   pchRubrique     ;// Adresse de la rubrique dans le fichier
    DWORD   dwIndexRubrique ;// Offset de la rubrique dans le fichier.

    // Mémorisation du caractère de fin de fichier :
    //chCaractere = pFicIni->pchVue[pFicIni->dwTaille];
    // Caractère de fin de chaîne :
    //pFicIni->pchVue[pFicIni->dwTaille] = 0;

    pchRubrique  = strstr(pFicIni->pchVue,pszRubrique);
    if(pchRubrique != NULL)
        {
        // Une occurence a été trouvée:
        // Calcul de l'offset de la rubrique :
        dwIndexRubrique  = (DWORD)(pchRubrique - (pFicIni->pchVue));
        dwIndexRubrique += strlen(pszRubrique);

        // Soit la valeur de l'index de lecture du fichier
        pFicIni->dwIndexLecture = dwIndexRubrique ;

        // Recherche de l'index de la fin de la rubrique :
        IniChercheCaractere(pFicIni,
                           '[',
                           pFicIni->dwIndexLecture,
                           &(pFicIni->dwFinRubrique));
        bTrouve = TRUE;
        }

    // On retourne au contexte de départ :
    //pFicIni->pchVue[pFicIni->dwTaille] = chCaractere ;

    return bTrouve;
}

/*----------------------------------------------------------------------------|
|	Helper recherche pour OID,type,valeur									  |																							
|----------------------------------------------------------------------------*/
BOOL    IniChercheCle(PINI_LECTURE        pFicIni,
                             PSZ                 pszCle,
                             PSZ                 pszDefaut,
                             PCHAR               pchBuffer,
                             DWORD               dwLgBuffer)
{
    BOOL    bTrouvee = FALSE   ;// Cle trouvée si TRUE.
    DWORD   dwLgCle            ;// Longueur de la clé
    PCHAR   pchValeurCle       ;// Clé trouvée
    PCHAR   pchDebLigne        ;// Début de la ligne
    PCHAR   pchFinLigne        ;// Fin de la ligne

    CHAR    szCle[256];
	CHAR chEnd = '[';

    // Clé recherchée:
    strcpy(szCle,pszCle);
    strcat(szCle,"=");

    // RAZ du buffer de destination
    memset(pchBuffer,0,dwLgBuffer);

    if(pszDefaut != NULL)
        {   
        // Valeur par défaut de la clé .    
        dwLgCle = min((USHORT)strlen(pszDefaut),dwLgBuffer);
        // Copie des données :
        strncpy(pchBuffer,pszDefaut,dwLgCle);
        }
    else
        {
        memset(pchBuffer,0,dwLgBuffer);
        }

    // Recherche de la clé dans la rubrique :
    // - on modifie temporairement le caractère '[' de fin de rubrique
    // en un caractère de fin de chaîne 0x00:
	// pour la recherche de la cle MIB_OID, la rubrique est la chaine complete donc pas de '['
	if( pFicIni->pchVue[pFicIni->dwFinRubrique] == chEnd )
		pFicIni->pchVue[pFicIni->dwFinRubrique] = 0;
	else
		chEnd = 0;

    // Recherche d'un occurence de la clé
    pchValeurCle = strstr(&pFicIni->pchVue[pFicIni->dwIndexLecture],szCle);

    if(pchValeurCle  != NULL)
        {
        // Une occurence a été trouvée :    
        
        // Recherche du début de laligne :
        pchDebLigne = strchr(pchValeurCle,'=');

        // Recherche du fin de laligne :
        pchFinLigne = strchr(pchValeurCle,'\r');
       
        if(pchDebLigne != NULL )
            {
            // On pointe sur le caractère suivant :
            pchDebLigne++;
            pchValeurCle = pchDebLigne;

            // Longueur de la clé trouvée: 
            if(pchFinLigne != NULL)
                {
                dwLgCle  = (DWORD)(pchFinLigne -  pchValeurCle);
                }
            else
                {
                dwLgCle = strlen(pchValeurCle);
                }

            dwLgCle =  min(dwLgCle,dwLgBuffer);

            // Copie de la valeur de la clé    
            strncpy(pchBuffer,pchValeurCle,dwLgCle);
            pchBuffer[dwLgCle] = 0;
            bTrouvee = TRUE;
            }
        }


    // Fin de recherche 
	if( chEnd )
		pFicIni->pchVue[pFicIni->dwFinRubrique] = chEnd;

    return bTrouvee;
}
/***********************************************************************************
Helper pour retrouver le type
***********************************************************************************/
BOOL   IniChercheMnemoparOID(PINI_LECTURE    pFicIni,
                             PSZ             pszOid,
							 PSZ			 pszFound,
							 INT			 iLengthMax)
{
PCHAR	pchOID,pchIndice1,pchIndice2;
CHAR	chsave;
BOOL	bRet = FALSE;
INT		iLongueur;
	//recherche de l'oid
	pchOID  = strstr(pFicIni->pchVue,pszOid);
	//on retrouve le mnemo
	if(pchOID)
	{
		//On remplace l'indice de l'occurrence pa r le carractère de fin de chaine; 
		chsave = pchOID[0];
		pchOID[0] = 0;
		//on recherche la dernière occurrence de '['
		pchIndice1 = strrchr(pFicIni->pchVue,'[');
		if(pchIndice1)
		{
			pchIndice2 = strrchr(pFicIni->pchVue,']');
			if(pchIndice2)
			{
				pchIndice2[0] = 0;
				//000000000011111111112
				//012345678901234567890
				//xxx[MNEMO]xxxxxxxxxxx
				iLongueur = pchIndice2 - pchIndice1;
				if(iLengthMax >= iLongueur)
				{
					sprintf(pszFound,"%s",&(pchIndice1[1]));
					bRet = TRUE;
				}
				else
					bRet = FALSE;
				//on restitu le caractère
				pchIndice2[0] = ']';	
			}
		}

		//on restitue la globlaité de la chaîne
		pchOID[0] = chsave;
	}

	return(bRet);
}
/***********************************************************************************
Helper pour retrouver le type
***********************************************************************************/
BYTE searchtype(PSZ pszType)
{
	BYTE byRet = 0;
	if(strncmp(pszType,STR_ASN_INTEGER,strlen(STR_ASN_INTEGER))==0)
		byRet =ASN_INTEGER;
	else if(strncmp(pszType,STR_ASN_UNSIGNED32,strlen(STR_ASN_UNSIGNED32))==0)
		byRet =ASN_UNSIGNED32;
	else if(strncmp(pszType,STR_ASN_COUNTER64,strlen(STR_ASN_COUNTER64))==0)
		byRet =ASN_COUNTER64;
	else if(strncmp(pszType,STR_ASN_OCTETSTRING,strlen(STR_ASN_OCTETSTRING))==0)
		byRet =ASN_OCTETSTRING;
	else if(strncmp(pszType,STR_ASN_BITS,strlen(STR_ASN_BITS))==0)	
		byRet =ASN_BITS;
	else if(strncmp(pszType,STR_ASN_OBJECTIDENTIFIER,strlen(STR_ASN_OBJECTIDENTIFIER))==0)
		byRet =ASN_OBJECTIDENTIFIER;
	else if(strncmp(pszType,STR_ASN_SEQUENCE,strlen(STR_ASN_SEQUENCE))==0)
		byRet =ASN_SEQUENCE;
	else if(strncmp(pszType,STR_ASN_IPADDRESS,strlen(STR_ASN_IPADDRESS))==0)
		byRet =ASN_IPADDRESS;
	else if(strncmp(pszType,STR_ASN_COUNTER32,strlen(STR_ASN_COUNTER32))==0)
		byRet =ASN_COUNTER32;
	else if(strncmp(pszType,STR_ASN_GAUGE32,strlen(STR_ASN_GAUGE32))==0)
		byRet =ASN_GAUGE32;
	else if(strncmp(pszType,STR_ASN_TIMETICKS,strlen(STR_ASN_TIMETICKS))==0)
		byRet =ASN_TIMETICKS;
	else if(strncmp(pszType,STR_ASN_OPAQUE,strlen(STR_ASN_OPAQUE))==0)
		byRet =ASN_OPAQUE;
	
	
	return(byRet);
}
#pragma warning(disable:4786 4091 4996) 
#define INCL_BASE

#include <windows.h>	       

#include <string>
#include <map>
#include <vector>
#include <boost/lexical_cast.hpp>
#include <boost/regex.hpp>

#include "devio.h"
#include "ServError.h"
#include "DevIOKitScrambleText.h"

#include "TelyoXmlDiscoveryImportSetupDll.h"

#include <DevIOKitvalue.h>

struct CaseInsensitiveLess {
	bool operator()(const std::string& l, const std::string& r) const { return stricmp(l.c_str(), r.c_str()) < 0; }
};

typedef std::map<std::string,std::string,CaseInsensitiveLess> DEVIO_DISCOVERY_NAME_MAP;

INT TelyoFileRename( char* pszFileOld, char* pszFileNew )
{
INT iReturn;

	// renommage en changeant la casse: pas de suppression
	if( _stricmp( pszFileOld, pszFileNew ))
		DeleteFile( pszFileNew );

	if( iReturn = rename( pszFileOld, pszFileNew ) == 0 )
		DevIOLogMsg( "TelyoFileRename", "Rename %s -> %s", pszFileOld, pszFileNew );
	else
		DevIOLogMsg( "TelyoFileRename", "Error rename %s -> %s", pszFileOld, pszFileNew );

return( iReturn );
}

extern "C" VOID Latin2UTF8(PCHAR achAttributValue,INT iLenUTF8,PCHAR achAttributValueUTF8)
{
INT iLenLatin;

	iLenLatin = strlen(achAttributValue);

	isolat1ToUTF8((PUCHAR)achAttributValueUTF8,&iLenUTF8,(PUCHAR)achAttributValue,&iLenLatin);
	achAttributValueUTF8[iLenUTF8] = 0;
}

extern "C" VOID UTF82Latin( PCHAR achAttributValueUTF8, INT iLen, PCHAR achAttributValue )
{
INT iLenUTF8;

	iLenUTF8 = strlen( achAttributValueUTF8 );
	UTF8Toisolat1( (PUCHAR)achAttributValue, &iLen, (PUCHAR)achAttributValueUTF8, &iLenUTF8 );
	achAttributValue[iLen] = 0;
}

BOOL TelyoCheckFindFile( char* pszFile )
{
BOOL bReturn = TRUE;

	if( strcmp( &pszFile[strlen( pszFile ) - strlen( FILE_REQUEST_XML )], FILE_REQUEST_XML ))
	{
		std::string renameFile = pszFile;
		//soit le fichier n'a pas du tout la bonne extension => renommer pour ne plus qu'il gene la boucle
		//soit l'extension n'est pas rigoureusement identique=> renommer pour que ce soit celle attendu
		if( _stricmp( &pszFile[strlen( pszFile ) - strlen( FILE_REQUEST_XML )], FILE_REQUEST_XML ))
		{
			renameFile += FILE_REQUEST_BAD;
			TelyoFileRename( pszFile, (char*)renameFile.c_str() );
			bReturn = FALSE;
		}
		else
		{
			strcpy( &pszFile[strlen( pszFile ) - strlen( FILE_REQUEST_XML )], FILE_REQUEST_XML );
			TelyoFileRename( (char*)renameFile.c_str(), pszFile );
		}
	}

return( bReturn );
}


USHORT TelyoSetSofbusPLAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
USHORT usErreur = DEVIO_OK;
CHAR				aucAddressModbus[DEVIO_LEN_ADDRESS+1];
CHAR				aucID1[DEVIO_LEN_ADDRESS+1];
CHAR				aucID2[DEVIO_LEN_ADDRESS+1];
PCHAR p1;

	strcpy(aucAddressModbus,"");
	strcpy(aucID1,"");
	strcpy(aucID2,"");

	if ((p1 = strchr(pchProtocolAddress,' ')) != 0 && strchr(p1 + 1, ' ') != 0)
	{
		sscanf(pchProtocolAddress, "%s %s %s", aucAddressModbus, aucID1, aucID2);

		if(strlen(aucAddressModbus) )
		{	
			sprintf(pchProtocolAddress,"-MOD %s",aucAddressModbus);
	
			if(strlen(aucID1) )
			{	
				sprintf(&pchProtocolAddress[strlen(pchProtocolAddress)]," -ID1 %s",aucID1);
	
				if(strlen(aucID2) )
				{	
					sprintf(&pchProtocolAddress[strlen(pchProtocolAddress)]," -ID2 %s",aucID2);
				}
				else
				{
					sprintf(&pchProtocolAddress[strlen(pchProtocolAddress)]," -ID2 0");
				}
			}
			else
			{
				sprintf(&pchProtocolAddress[strlen(pchProtocolAddress)]," -ID1 0 -ID2 0");
			}
		}
		else
		{
			sprintf(pchProtocolAddress,"-MOD 0 -ID1 0 -ID2 0");
		}
	}

return(usErreur);
}

USHORT TelyoSetTrsIIAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
USHORT usErreur = DEVIO_OK;
/*
UCHAR				aucAddress[DEVIO_LEN_ADDRESS+1];
// specifics parameters (adresse..)

	if(strchr(pchProtocolAddress,' '))
	{
		// l'adresse comporte un espace => il faut la mettre entre guillemet.
		sprintf(aucAddress,"%c%s%c",'"',pchProtocolAddress,'"');
		strcpy(pchProtocolAddress,aucAddress);
	}
*/
return(usErreur);
}

USHORT TelyoSetNapbusAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
USHORT usErreur = DEVIO_OK;
CHAR				aucAddressModbus[DEVIO_LEN_ADDRESS+1];
// specifics parameters (adresse..)
PCHAR pchEspace;

	strcpy(aucAddressModbus,pchProtocolAddress);

	if(pchEspace = strchr(aucAddressModbus,' '))
	{
		*pchEspace = 0;
		// ok, deux paramètres => adresse modbus + adresse site
		sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -MOD %s ",
					aucAddressModbus);
		// dans l'adresse, l'identifiant site pour appel entrant
		strcpy(pchProtocolAddress,pchEspace+1);
	}
	else
	{
		// un parametre => adresse modbus 
		sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -MOD %s ",
					aucAddressModbus);
		// dans l'adresse, l'identifiant site pour appel entrant
		strcpy(pchProtocolAddress,"");

	}
return(usErreur);
}

USHORT TelyoSetSincomAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
USHORT usErreur = DEVIO_OK;
PCHAR pchEspace1, pchEspace2;

	if (pchEspace1 = strchr(pchProtocolAddress,' '))
	{
		*pchEspace1 = 0;
		if (pchEspace2 = strchr(pchEspace1 + 1,' '))
		{
			*pchEspace2 = 0;
			
			sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -HOST %s -FOH %s", pchEspace1 + 1, pchEspace2 + 1);
	
		}
		else
			sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -HOST %s", pchEspace1 + 1);
	}

return usErreur;
}

USHORT TelyoSetS7AddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
USHORT usErreur = DEVIO_OK;
PCHAR pchEspace1,pchEspace2,pchEspace3,pchEspace4;
	
	if (pchEspace1 = strchr(pchProtocolAddress,' '))
	{
		*pchEspace1 = 0;
		std::string str1= pchEspace1 + 1;
		if (str1.find("RS") != std::string::npos)
		{
			if (pchEspace2 = strchr(pchEspace1 + 1,' '))
			{
				*pchEspace2 = 0;
				if (pchEspace3 = strchr(pchEspace2 + 1,' '))
				{
					*pchEspace3 = 0;
					if (pchEspace4 = strchr(pchEspace3 + 1,' '))
					{
						*pchEspace4 = 0;
						sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -TYPE %s -RACK %s -SLOT %s",pchEspace2 + 1 ,pchEspace3 + 1, pchEspace4 + 1);
					}
					else
					{
						sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -TYPE %s -RACK %s",pchEspace2 + 1 ,pchEspace3 + 1);
					}
				}
				else
				{
				  	sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -TYPE %s",pchEspace2 + 1);
				}
			}
		}
		else if(str1.find("TSAP") != std::string::npos)
		{
			if (pchEspace2 = strchr(pchEspace1 + 1,' '))
			{
				*pchEspace2 = 0;
				if (pchEspace3 = strchr(pchEspace2 + 1,' '))
				{
					*pchEspace3 = 0;
					sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -LOCTSAP %s -REMTSAP %s",pchEspace2 + 1 ,pchEspace3 + 1);
				}
				else
				{
				  	sprintf(&pchProtocolParameters[strlen(pchProtocolParameters)]," -LOCTSAP %s",pchEspace2 + 1);
				}
			}
		}
		else
		{
			usErreur=DEVIO_NO_OK;
		}
	}
return usErreur;
}
USHORT TelyoSetBacnetAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
	PCHAR pchEspace;
	std::string fullParameters = pchProtocolParameters;
	if (pchEspace = strstr(pchProtocolAddress, " -SC "))
	{
		*pchEspace = 0;
		fullParameters += " ";
		fullParameters += pchEspace + 1;
		fullParameters += '\0';
		fullParameters.copy(pchProtocolParameters, DEVIO_LEN_PARAMETERS);
	}

	if (pchEspace = strstr(pchProtocolAddress, " -PATH "))
	{
		*pchEspace = 0;
		fullParameters += " ";
		fullParameters += pchEspace + 1;
		fullParameters += '\0';
		fullParameters.copy(pchProtocolParameters, DEVIO_LEN_PARAMETERS);
	}

	return DEVIO_OK;
}
USHORT TelyoSetOPCUAClientAddressAndParameters(PCHAR pchModel, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters)
{
	PCHAR pchEspace;
	std::string fullParameters = pchProtocolParameters;
	if (pchEspace = strstr(pchProtocolAddress," -UD "))
	{
		*pchEspace = 0;
		fullParameters += " ";
		fullParameters += pchEspace + 1;
		fullParameters += '\0';
		fullParameters.copy( pchProtocolParameters, DEVIO_LEN_PARAMETERS );
	}

	return DEVIO_OK;
}
USHORT TelyoSetAddressAndParameters(PCHAR pchModel, PCHAR pchImportTool, PCHAR pchInterfaceEq, PCHAR pchProtocolAddress, PCHAR pchProtocolParameters, TELYO_CALL_KIND eCallKind, PCHAR pchCallAddress)
{
USHORT usErreur = DEVIO_OK;
PCHAR pch = 0;

	if ( pchImportTool && _stricmp( pchImportTool, IMPORT_TOOL_SINCOM )== 0 ) // Prioritaire
	{
		usErreur = TelyoSetSincomAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if ( pchImportTool && (_stricmp( pchImportTool, IMPORT_TOOL_S7 )== 0  || 
			_stricmp( pchImportTool, IMPORT_TOOL_KEP_S7 )== 0)) // Prioritaire
	{
		usErreur = TelyoSetS7AddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if ( pchImportTool && _stricmp( pchImportTool, IMPORT_TOOL_SMS_SOFREL )== 0 ) // Prioritaire
	{
		// Rien
	}
	else if ((((pch = strstr(pchModel, "S4")) != 0 ||
		(pch = strstr(pchModel, MODEL_S550)) != 0 ||
		(pch = strstr(pchModel, MODEL_S500)) != 0 ||
		(pch = strstr(pchModel, MODEL_S50)) != 0 ||
		(pch = strstr(pchModel, MODEL_S15)) != 0 ||
		(pch = strstr(pchModel, MODEL_S10)) != 0 ||
		(pch = strstr(pchModel, MODEL_CELLBOX)) != 0 ||
		(pch = strstr(pchModel, MODEL_TELBOX)) != 0 ||
		(pch = strstr(pchModel, MODEL_LS)) != 0) &&
		pch == pchModel) && strstr(pchModel, "ASN") != 0)
	{
		// Rien
	}
	else if (((pch = strstr(pchModel, "S4")) != 0 ||
		(pch = strstr(pchModel, MODEL_S550)) != 0 ||
		(pch = strstr(pchModel, MODEL_S500)) != 0 ||
		(pch = strstr(pchModel, MODEL_S50)) != 0 ||
		(pch = strstr(pchModel, MODEL_S15)) != 0 ||
		(pch = strstr(pchModel, MODEL_S10)) != 0 ||
		(pch = strstr(pchModel, MODEL_CELLBOX)) != 0 ||
		(pch = strstr(pchModel, MODEL_TELBOX)) != 0 ||
		(pch = strstr(pchModel, MODEL_LS)) != 0) &&
		pch == pchModel)
	{
		// L'adresse comporte : l'adresse MODBUS, l'ID1 et l'ID2 du PL
		usErreur = TelyoSetSofbusPLAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if((_stricmp(pchModel,MODEL_CLIP)==0)	||
		(_stricmp(pchModel,MODEL_FORCE)==0)	||
		(_stricmp(pchModel,MODEL_DOMINNO)==0)	||
		(_stricmp(pchModel,MODEL_EASY)==0))
	{
		usErreur = TelyoSetTrsIIAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if ( strstr( pchModel, MODEL_TBC ) != 0 ||
			strstr( pchModel, MODEL_XFLOW ) != 0 ||
			pchImportTool && stricmp( pchImportTool, IMPORT_TOOL_PERAXML )== 0 ) // NAPAC - PERAX : même combat
	{
		usErreur = TelyoSetNapbusAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if((_stricmp(pchModel,MODEL_IQ2)==0)	||
		(_stricmp(pchModel,MODEL_IQ3)==0)	)
	{
		// rien
	}
	else if (_stricmp(pchModel,MODEL_STCTELYO)==0)
	{
		// rien
	}
	else if (pchImportTool && stricmp(pchImportTool, IMPORT_TOOL_BACnet) == 0)
	{
		usErreur = TelyoSetBacnetAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if ( ( pchImportTool && _stricmp( pchImportTool, IMPORT_TOOL_SOFTOOLS )== 0 && pch == pchModel ) ||
				( pchInterfaceEq && ( strstr( pchInterfaceEq, "sofbus" ) != 0 || strstr( pchInterfaceEq, "lacbus" ) != 0 ) ) )
	{
		// L'adresse comporte : l'adresse MODBUS, l'ID1 et l'ID2 du PL
		usErreur = TelyoSetSofbusPLAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}
	else if (pchImportTool && stricmp( pchImportTool, IMPORT_TOOL_OPCUA )== 0 )
	{
		usErreur = TelyoSetOPCUAClientAddressAndParameters(pchModel, pchProtocolAddress, pchProtocolParameters);
	}

return(usErreur);
}

BOOL TelyoExtractParameterPsz(PSZ pszAllParameters,PSZ pszParameterLookfor,PSZ pszValue)
{
PSZ		pszParameter ;
CHAR	pszAllParametersSave[MAX_PATH+1];
PCHAR	pcEspace;
BOOL    bFind = FALSE ;

	strcpy(pszValue,"??");

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameter = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameter = pszParameter + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur ACSII du paramètre
		pcEspace = strchr(pszParameter,' ');
		
		if(pcEspace)
		{
			*pcEspace = 0 ;
		}

		strcpy(pszValue,pszParameter);
		bFind = TRUE ;
	}

return(bFind);
}

BOOL TelyoExtractUserPasswordPsz(PSZ pszAllParameters,PSZ pszUser,PSZ pszPassword)
{
PCHAR	pcEspace;
BOOL    bFindUser = FALSE, bFindPassword = FALSE;

	// CGI colle les données et les prefixes....c'est pas sympa "-p1 XXXX-p2 YYYY"

	pcEspace = strstr(pszAllParameters,TELYO_ID_PASSWORD_CGI);

	if(pcEspace)
	{
		// mettre une espace.
		*pcEspace = ' ' ;
	}

	bFindUser = TelyoExtractParameterPsz(pszAllParameters,TELYO_ID_USER_CGI,pszUser);

	if(!bFindUser)
	{
		bFindUser = TelyoExtractParameterPsz(pszAllParameters,
										TELYO_ID_USER,pszUser);

	}

	if(pcEspace)
	{
		// remettre le moins.
		*pcEspace = '-' ;
	}


	bFindPassword = TelyoExtractParameterPsz(pszAllParameters,
			TELYO_ID_PASSWORD_CGI,pszPassword);

	if(!bFindPassword)
	{
		bFindPassword = TelyoExtractParameterPsz(pszAllParameters,
					TELYO_ID_PASSWORD,pszPassword);
	}

	if (bFindPassword)
	{
		char pwd[DEVIO_LEN_PASSWORD + 1];
		// Test pour traiter le cas des password deja encodes
		if (DevIOKitUnscrambleText64(pszPassword, pwd, DEVIO_LEN_PASSWORD) == DEVIO_OK)
			strcpy(pszPassword, pwd);

		DevIOKitScrambleText64((PSZ)pszPassword, pwd, DEVIO_LEN_PASSWORD);
		strcpy(pszPassword, pwd);
	}

return bFindUser || bFindPassword;
}

TELYO_CALL_KIND TelyoCallKindFromString( const char *prop_val )
{
	if ( strcmp( prop_val, "PSTN" ) == 0 )
		return TELYO_PSTN;
	else if ( strcmp( prop_val, "TCPIP" ) == 0 )
		return TELYO_TCPIP_S;
	else if ( strcmp( prop_val, "NULL" ) == 0 )
		return TELYO_NULL_KIND;
	else
		return TELYO_UNKNOWN_KIND;
}

VOID TelyoSetCallAddress( PTELYO_XML_DEVICE_REQUEST *ppsDevice, _PDEVIO_EQUIPMENT psDevioEquipment )
{
USHORT usCmpChannel;

	for( usCmpChannel = 0; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++ )
	{
		TELYO_CALL_KIND kind = TELYO_NULL_KIND;
		USHORT i;

		if (psDevioEquipment->ausChannelNumber[usCmpChannel] == DEVIO_UNSIGNIFIANT && usCmpChannel >= 1)
			break;

		if (strncmp( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-PSTN ", 6 ) == 0 )
			kind = TELYO_PSTN;
		else if (strncmp( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-TCP S ", 7 ) == 0 )
			kind = TELYO_TCPIP_S;
		else if (strncmp( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-TCP C ", 7 ) == 0 )
			kind = TELYO_TCPIP_C;
		else if (strncmp( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-UDP ", 5 ) == 0 )
			kind = TELYO_UDPIP;
		else if (strncmp( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-TLS ", 5 ) == 0 )
			kind = TELYO_TLSIP;

		if ((*ppsDevice)->usCallKind[usCmpChannel] == TELYO_MAX_CALL_KIND)
		{
			// Gestion par numéro
			i = usCmpChannel;
		}
		else
		{
			// Gestion par type
			for (i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i)
			{
				if ( (*ppsDevice)->usCallKind[i] == kind
					|| ( kind == TELYO_UDPIP && (*ppsDevice)->usCallKind[i] == TELYO_TCPIP_S )
					|| ( kind == TELYO_TLSIP && (*ppsDevice)->usCallKind[i] == TELYO_TCPIP_S )
					|| ( kind == TELYO_TCPIP_C && (*ppsDevice)->usCallKind[i] == TELYO_TCPIP_S ) )
					break;
				else if ( (*ppsDevice)->usCallKind[i] == TELYO_UNKNOWN_KIND )
				{
					i = DEVIO_MAX_CHANNEL_EQ;
					break;
				}
			}
		}

		if (i == DEVIO_MAX_CHANNEL_EQ)
			continue;

		switch( kind )
		{
		case TELYO_PSTN:
			sprintf( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-PSTN %s", (*ppsDevice)->achCallAddress[i] );
			break;

		case TELYO_UDPIP:
		case TELYO_TLSIP:
		case TELYO_TCPIP_S:
		case TELYO_TCPIP_C:
			{
			PCHAR p = strchr( (*ppsDevice)->achCallAddress[i], ':' );
			BOOL tls = (kind == TELYO_TLSIP);
			BOOL udp = (kind == TELYO_UDPIP);
			BOOL client = (kind == TELYO_TCPIP_C);
			if ( p != 0 )
			{
				int iNb = p - (*ppsDevice)->achCallAddress[i];
				if(tls)
					sprintf( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "%s %s %*.*s %s", "-TLS", (client ? "C" : "S"), iNb, iNb, (*ppsDevice)->achCallAddress[i], p + 1 ); 
				else if(udp)
					sprintf( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "%s %s %*.*s %s", "-UDP", (client ? "C" : "S"), iNb, iNb, (*ppsDevice)->achCallAddress[i], p + 1 ); 
				else
					sprintf( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "%s %s %*.*s %s", "-TCP", (client ? "C" : "S"), iNb, iNb, (*ppsDevice)->achCallAddress[i], p + 1 ); 
			}
			else
				strcpy( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], (*ppsDevice)->achCallAddress[i] );
			}
			break;

		case TELYO_NULL_KIND:
			strcpy( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], (*ppsDevice)->achCallAddress[i] );
			break;

		default:
			sprintf( (char*)psDevioEquipment->aucCallAddress[usCmpChannel], "-PSTN %s", (*ppsDevice)->achCallAddress[i] );
			break;
		}
	}

}
VOID CleanName(PSZ pszOut,PSZ pszIn)
{
	std::string Name = std::string(pszIn);

	std::string::size_type len = Name.length();
	while ( len > 1 && Name[ len - 1 ] == ' ' )
	{
		Name = Name.erase( --len );
	}

	for(std::string::size_type i = 0 ; i < len; ++i )
	{
		std::string::value_type c = Name[i];
		if(c == 'à' || c == 'â' || c == 'ä')
		{
			Name[i] = 'a';
		}
		else if(c == 'À' || c == 'Â' || c == 'Ä')
		{
			Name[i] = 'A';
		}
		else if(c == 'ç')
		{
			Name[i] = 'c';
		}
		else if(c == 'Ç')
		{
			Name[i] = 'C';
		}
		else if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			Name[i] = 'e';
		}
		else if( c == 'É' || c == 'È' || c == 'Ê' || c == 'Ë' )
		{
			Name[i] = 'E';
		}
		else if( c == 'ì' || c == 'ï' || c == 'î' )
		{
			Name[i] = 'i';
		}
		else if( c == 'Ì' || c == 'Ï' || c == 'Î' )
		{
			Name[i] = 'I';
		}
		else if(c == 'ø' || c == 'ô' || c == 'õ' || c == 'ö' || c == 'ò')
		{
			Name[i] = 'o';
		}
		else if(c == 'Ø' || c == 'Ô' || c == 'Õ' || c == 'Ö' || c == 'Ò')
		{
			Name[i] = 'O';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			Name[i] = 'u';
		}
		else if(c == 'Ù' || c == 'Û' || c == 'Ü')
		{
			Name[i] = 'U';
		}
		else if(c == 'ÿ')
		{
			Name[i] = 'y';
		}
		else if(c == 'Ÿ')
		{
			Name[i] = 'Y';
		}
		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			Name[i] = c;
		}
		else
		{
			Name[i] = '_';
		}
	}

	std::string::size_type p;
	while ( ( p = Name.find( "__" ) ) != std::string::npos )
	{
		Name = Name.erase( p, 1 );
	}
	len = Name.length();
	while ( len > 1 && Name[ len - 1 ] == '_' )
	{
		Name = Name.erase( --len );
	} 

	if( Name.length() && (Name.find( "_EnDeRsCoRe_")==0))
	{
		Name.erase(1,strlen("EnDeRsCoRe_"));
	}
	else
	{
		len = Name.length();
		if(len > 1 &&  Name[0] == '_')
		{
			Name = Name.erase(0,1);
		}
	}
	memset(pszOut,0,DEVIO_LEN_OBJECT_NAME+1);
	Name.copy(pszOut,DEVIO_LEN_OBJECT_NAME+1,0);
}

VOID CreateRealName(PSZ pszOut,PSZ pszIn,PSZ pszSuffix,PTELYO_XML_DEVICE_REQUEST psRequest,BOOL bUnic,PSZ pszAddress)
{
	std::string Name;
	std::string In = std::string(pszIn);
	std::string Suffix = std::string(pszSuffix);
	std::string Address = std::string(pszAddress);
	std::string SuffixFinal;
	USHORT usNumber = 1;
	DEVIO_DISCOVERY_NAME_MAP * pNamesMap = (DEVIO_DISCOVERY_NAME_MAP*) psRequest->pvNamesMap;
	DEVIO_DISCOVERY_NAME_MAP::iterator ii;

	do
	{
		if(usNumber == 1)
			SuffixFinal =  Suffix;
		else
			SuffixFinal = std::string("_") + boost::lexical_cast<std::string>(usNumber) + Suffix;
		usNumber++;
		if(In.length() >  ( DEVIO_LEN_OBJECT_NAME - SuffixFinal.length()) )
			Name = In.erase(DEVIO_LEN_OBJECT_NAME - SuffixFinal.length()) + SuffixFinal;
		else
			Name = In + SuffixFinal;
		
		if(pNamesMap == NULL)
			pNamesMap = new DEVIO_DISCOVERY_NAME_MAP();

		ii = pNamesMap->find(Name);
		if(ii == pNamesMap->end())
		{
			pNamesMap->insert( std::pair<std::string,std::string>(Name,Address) );
			break;
		}
		else if(!bUnic)
		{
			if(Address == ii->second)
				break;
		}

	}while(1);
	memset(pszOut,0,DEVIO_LEN_OBJECT_NAME+1);
	Name.copy(pszOut,DEVIO_LEN_OBJECT_NAME+1,0);
	psRequest->pvNamesMap = pNamesMap;

}

VOID FreeNamesMap(PTELYO_XML_DEVICE_REQUEST psRequest)
{
	DEVIO_DISCOVERY_NAME_MAP * pNamesMap = (DEVIO_DISCOVERY_NAME_MAP*) psRequest->pvNamesMap;
	
	if(pNamesMap != NULL)
	{
		delete pNamesMap;
		pNamesMap = NULL;
	}
}

void TakeFirstOption(std::string& parameters, std::string& option, bool& hyphen)
{
	while (true)
	{
		size_t p = parameters.find_first_of("-\"");
		if (p != std::string::npos && parameters[p] == '"')
		{
			p = parameters.find('"', p+1);
			if (p != std::string::npos)
				p = parameters.find('-', p+1);
		}

		if (p == std::string::npos)
		{
			option += parameters;
			parameters = "";
			hyphen = false;
		}
		else
		{
			if (p == 0 || parameters.substr(p - 1, 1) == " ")
			{
				option += parameters.substr(0, p);
				parameters.erase(0, p + 1);
				hyphen = true;
			}
			else
			{
				option += parameters.substr(0, p + 1);
				parameters.erase(0, p + 1);
				continue;
			}
		}
		break;
	}

	// trim
	while (option.size() > 0 && option[0] == ' ')
		option.erase(0, 1);
	while (option.size() > 0 && option[option.size()-1] == ' ')
		option.erase(option.size() - 1);
}

void MergeParameters(PUCHAR pucParameters, const char *property)
{
	std::string parameters((PSZ)pucParameters);
	typedef std::map<std::string, std::pair<std::string, size_t> > OptionMap;
	OptionMap options;
	bool hyphen = false;
	size_t idx = 0;

	while (!parameters.empty())
	{
		std::string option = hyphen ? "-" : "";
		TakeFirstOption(parameters, option, hyphen);
		if (!option.empty())
		{
			std::string param;
			size_t p = option.find(' ');
			if (p != std::string::npos)
			{
				param = option.substr(p + 1);
				option.erase(p);
			}
			options[option] = std::make_pair(param, idx++);
		}
	}

	std::string additionals(property);
	hyphen = false;
	while (!additionals.empty())
	{
		std::string option = hyphen ? "-" : "";
		TakeFirstOption(additionals, option, hyphen);
		if (!option.empty())
		{
			std::string param;
			size_t p = option.find(' ');
			if (p != std::string::npos)
			{
				param = option.substr(p + 1);
				option.erase(p);
			}

			options[option] = std::make_pair(param, idx++);
		}
	}

	std::vector<std::string> orderedOptions(idx);
	for (OptionMap::iterator ii = options.begin(); ii != options.end(); ++ii)
	{
		std::string option = ii->first;
		if (!ii->second.first.empty())
			option += " " + ii->second.first;
		orderedOptions[ii->second.second] = option;
	}

	std::string finalOptions;
	for (size_t i = 0; i < orderedOptions.size(); ++i)
	{
		if (orderedOptions[i].empty())
			continue;

		if (finalOptions.length() + orderedOptions[i].length() + 1 > DEVIO_LEN_PARAMETERS)
			break;

		if (!finalOptions.empty())
			finalOptions += " ";

		finalOptions += orderedOptions[i];
	}

	strcpy((PSZ)pucParameters, finalOptions.c_str());
}

VOID TelyoSetAsciiValue(USHORT usObjectType, _PDEVIO_VALUE psValue, PSZ pszValue)
{
	std::string v = pszValue;
	if (v.empty())
		return;
	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>( usObjectType), *psValue);
	USHORT state = devioValue << v;
}

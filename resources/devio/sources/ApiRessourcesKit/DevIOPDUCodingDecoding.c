/******************************************************************************/
//
// NOM DU FICHIER: DevIOPDUCodingdecoding.c			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de codage et décodage de PDU.
//	
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/09/2004
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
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
#include "DevIOKitinternal.h"

BYTE  byPDUDisorderLastByte;
ULONG ulPDUDisorderRandom ;

enum _DevioPDUDisorderType{
	DEVIO_PDU_DISORDER_PARASITES_AMONT,
	DEVIO_PDU_DISORDER_PARASITES_AVAL,
	DEVIO_PDU_DISORDER_PERTE_AMONT,
	DEVIO_PDU_DISORDER_PERTE_AVAL,
	DEVIO_PDU_DISORDER_REMPLACE_CARACTERES,
	DEVIO_MAX_PDU_DISORDER_TYPE
};


VOID TypeCoding(PUSHORT pusTypeCoding, PDEVIO_SRV_READWRITE psReadWriteData, USHORT usCmp)
{
PCHAR pcMoto, pcIntel;
CHAR  aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1], aucBlocParameters[DEVIO_LEN_PARAMETERS+1];
CHAR  aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];

   strcpy(aucEquipmentParameters, psReadWriteData->aucEquipmentParameters);
   strcpy(aucBlocParameters, psReadWriteData->aucBlocParameters);
   strcpy(aucParameters, psReadWriteData->sObject[usCmp].aucParameters);

   // 
   if( pcMoto = strstr(aucEquipmentParameters, MOTO_CODING) )
   {
	  if( (((pcIntel = strstr(aucBlocParameters, INTEL_CODING)) == NULL) &&
		 ((pcIntel = strstr(aucParameters, INTEL_CODING)) == NULL)) ||
		 ((pcIntel = strstr(aucBlocParameters, INTEL_CODING)) &&
		 (pcMoto = strstr(aucParameters, MOTO_CODING))) )
	  {
		 *pusTypeCoding = DEVIO_PDU_MOTOROLA_CODING;
	  }
	  else
	  {
		 *pusTypeCoding = DEVIO_PDU_INTEL_CODING;
	  }
   }
   //
   else
   {
	  if( (((pcMoto = strstr(aucBlocParameters, MOTO_CODING)) == NULL) &&
		 ((pcMoto = strstr(aucParameters, MOTO_CODING)) == NULL) ) ||
		 ((pcMoto = strstr(aucBlocParameters, MOTO_CODING)) &&
		 (pcIntel = strstr(aucParameters, INTEL_CODING))) )
	  {
		 *pusTypeCoding = DEVIO_PDU_INTEL_CODING;
	  }
	  else
	  {
		 *pusTypeCoding = DEVIO_PDU_MOTOROLA_CODING;
	  }	  
   }
}

USHORT GetDataTypeSize( USHORT usTypeData )
{
	switch(usTypeData)
	{
		case DEVIO_DATA_DOUBLE:	
			return sizeof( DOUBLE );
		case DEVIO_DATA_FLOAT:
			return sizeof( FLOAT );
		case DEVIO_DATA_UINT:
			return sizeof( UINT );
		case DEVIO_DATA_INT:
			return sizeof( INT );
		case DEVIO_DATA_ULONG:
			return sizeof( ULONG );
		case DEVIO_DATA_LONG:
			return sizeof( LONG );
		case DEVIO_DATA_BYTE:
			return sizeof( BYTE );
		case DEVIO_DATA_UCHAR:
			return sizeof( UCHAR );
		case DEVIO_DATA_CHAR:
			return sizeof( CHAR );
		case DEVIO_DATA_USHORT:
			return sizeof( USHORT );
		case DEVIO_DATA_SHORT:   
			return sizeof( SHORT );
		default:
			return 1;
	}
}

USHORT DevIOPDUGetAddressIndex(PSZ pszAddress, USHORT usPDUSize,
							   PUSHORT pusByteNumber, 
							   PUSHORT pusBitNumber,  
							   PUSHORT pusNumberOfBits,
							   PUSHORT pusElementSize)
{
USHORT usErreur = DEVIO_OK ;
PCHAR pcBegin,pcSlash1,pcSlash2;

	*pusBitNumber = *pusNumberOfBits =  DEVIO_UNSIGNIFIANT_S ;
	*pusElementSize = 1; // Octet par défaut
	
	// l'adresse est de type "RangOctet" ou "RangOctet/RangBitDansOctet" ou
	// "RangOctet/RangBitDansOctet/NombreDeBits"
	pcBegin = pszAddress;
	if ( *pcBegin == 'B' || *pcBegin == 'W' || *pcBegin == 'D' )
	{
		CHAR e = *pcBegin;
		*pusElementSize = ( e == 'B' ? 1 : ( e == 'W' ? 2 : 4 ) );
		pcBegin += 1;
		*pusByteNumber = atoi(pcBegin);
	}
	else if ( *pcBegin >= '0' && *pcBegin <= '9' )
	{
		*pusByteNumber = atoi(pcBegin);
	}
	else
	{
		*pusByteNumber = DEVIO_UNSIGNIFIANT_S;
		usErreur = DEVIO_BAD_PARAMETERS;
	}

	if( *pusByteNumber >=0 && *pusByteNumber < usPDUSize )
	{
		// y-a-t-il un Slash ?
		pcSlash1 = strchr(pcBegin,DEVIO_BREAK_STANDARD_ADDRESS);
		
		if(pcSlash1)
		{
			// le rang du bit dans l'octet est derrière le /
			*pusBitNumber = atoi(&pcSlash1[1]);

			if( *pusBitNumber >= 0 && *pusBitNumber < 8 * *pusElementSize )
			{
				// y-a-t-il un Slash encore derrière ?
				pcSlash2 = strchr(pcSlash1+1,DEVIO_BREAK_STANDARD_ADDRESS);
				
				if(pcSlash2)
				{
					// le nombre de bits est derrière le numéro de bits...
					*pusNumberOfBits = atoi(&pcSlash2[1]);

					if ( *pusNumberOfBits == 0 )
					{
						// on pointe en dehors d'un element !!
						*pusNumberOfBits = DEVIO_UNSIGNIFIANT_S;
						usErreur = DEVIO_BAD_PARAMETERS;
					}
					else if ( *pusBitNumber + *pusNumberOfBits > *pusElementSize * 8 )
					{
						// on pointe en dehors d'un element !!
						*pusNumberOfBits = DEVIO_UNSIGNIFIANT_S;
						usErreur = DEVIO_BAD_PARAMETERS;
					}
					else if ( 8 * usPDUSize < ( *pusByteNumber * 8 ) + *pusBitNumber + *pusNumberOfBits )
					{
						// on pointe en dehors de la trame !!
						*pusByteNumber = DEVIO_UNSIGNIFIANT_S;
						// on pointe en dehors de la trame !!
						*pusNumberOfBits = DEVIO_UNSIGNIFIANT_S;
						usErreur = DEVIO_TOO_SMALL;
					}
				}

			}
			else
			{
				// on pointe en dehors de l'octet !!
				*pusBitNumber = DEVIO_UNSIGNIFIANT_S;
				usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
	}
	else if ( usErreur == DEVIO_OK )
	{
		// on pointe en dehors de la trame !!
		*pusByteNumber = DEVIO_UNSIGNIFIANT_S;
		usErreur = DEVIO_TOO_SMALL;
	}
	if ( *pusByteNumber != DEVIO_UNSIGNIFIANT_S )
	{
		*pusByteNumber *= *pusElementSize;
	}

return(usErreur);
}


VOID CondInvertValue(PVOID pvData, USHORT usSize, BOOL bInvert)
{
BYTE b1;
PBYTE pbByte;
INT i;

	if ( !bInvert )
		return;

	pbByte = (PBYTE)pvData;

	switch(usSize)
	{
		case 0:
		case 1:
			break;
		default:
			for ( i = 0; i < usSize / 2; ++i )
			{
				b1 = pbByte[i];
				pbByte[i] = pbByte[usSize-i-1];
				pbByte[usSize-i-1] = b1;
			}
			break;
	}
}

// cette fonction décode une donnée en fonction de son adresses//
// En fonction du type d'Entrée (BOOL-DOUBLE), la valeur est retournée
// Le décodage est soit de type INTEL (pf-PF) ou MOTOROLA (PF-pf)
// les adresses sont de type "RangOctet" ou "RangOctet/RangBit" ou "RangOctet/RangBit/NumberOfBit"
//
USHORT DevIOPDUDecodeData(BOOL bInvertElement, BOOL bInvertObject, BYTE abyPDU[], USHORT usPDUSize, PSZ pszAddress,
			      USHORT usTypeData,_PDEVIO_VALUE psValue,PSZ pszParameters)
{
USHORT usErreur=DEVIO_OK;
USHORT usByteNumber; 
USHORT usBitNumber;  
USHORT usNumberOfBits;
USHORT usElementSize;
BYTE byMasque;
USHORT usLenString;
PUSHORT	pusWchar;	
USHORT	usCmp;
USHORT  usDataSize = 0, usDataSizeInBits;

	// Décoder l'adresse standard qui est sous la forme 
	//
	//			[EusByteNumber/usBitNumber/usNumberOfBits]
	//			E optionnel parmi B, W ou D ( Byte, Word, Double )
	//
	usErreur = DevIOPDUGetAddressIndex(pszAddress, usPDUSize,
					   &usByteNumber,  &usBitNumber, &usNumberOfBits, &usElementSize);
	
	if(!usErreur)
	{
		// c'est pour l'instant cohérent : en terme d'octets, on ne dépasse pas le PDU.
	    switch(usTypeData)
	    {
		case DEVIO_DATA_BOOL:
			if(usBitNumber != DEVIO_UNSIGNIFIANT_S)
			{
				USHORT usBit = usBitNumber, usOffset = 0;
				while ( usBit >= 8 )
				{
					usOffset += 1;
					usBit -= 8;
				}
				if ( bInvertElement )
				{
					usOffset = usElementSize - usOffset - 1;
				}

				// il faut extraire un bit dans l'élément
				// on cree un masque avec le bit demandé à 1
				byMasque = 1 << usBit;

				if( abyPDU[usByteNumber + usOffset] & byMasque ) 
				{
					// l'octet masqué est différent de 0 => le bit est à 1
					psValue->b = TRUE ;
				}
				else
				{
					// l'octet masquer n'est pas différent de 0 => le bit est à 0
					psValue->b = FALSE ;
				}
			}
			else
			{
				// on extrait un BOOL codé sur un octet
				psValue->b = (BOOL)abyPDU[usByteNumber];
			}
			break;
		case DEVIO_DATA_DOUBLE:	
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			usDataSize = GetDataTypeSize( usTypeData );
			usDataSizeInBits = usDataSize * 8;
			if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
			{
				if ( usNumberOfBits != DEVIO_UNSIGNIFIANT_S )
					usDataSizeInBits = usBitNumber + usNumberOfBits;
				else
					usDataSizeInBits = usBitNumber + 1;
			}

			if ( 8 * usPDUSize >= 8 * usByteNumber + usDataSizeInBits )
			{
				INT i;
				for ( i = 0; i < max( 1, usDataSize / usElementSize ); ++i )
				{
					ULONG ulElement = 0;
					INT iOffset;
					if ( bInvertObject )
						iOffset = ( ( usDataSize / usElementSize ) - i - 1 ) * usElementSize;
					else
						iOffset = i * usElementSize;

					memcpy( &ulElement, &abyPDU[ usByteNumber + iOffset ], usElementSize );
					CondInvertValue( &ulElement, usElementSize, bInvertElement );
					if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
					{
						ULONG ulMasque = 0xFFFFFFFF;
						if ( usNumberOfBits == DEVIO_UNSIGNIFIANT_S )
							usNumberOfBits = 1;

						ulMasque = ~( ulMasque << usNumberOfBits );

						ulElement = ( ulElement >> usBitNumber ) & ulMasque;
					}

					memcpy( &((PBYTE)psValue)[ i * usElementSize ], &ulElement, usElementSize );
				}
			}
			else
			{
				// on pointe en dehors de la trame !!
				usErreur = DEVIO_TOO_SMALL;
			}
			break;
		case DEVIO_DATA_ARRAY:
			if ( usByteNumber >= 0 && usByteNumber <= usPDUSize - psValue->sBuffer.usLengthMax )
			{
				ULONG ulZero = 0;
				USHORT usLength = 0;
				INT j;
				PBYTE pbyArrayValue = (PBYTE)psValue->sBuffer.pvData;
				usDataSize = GetDataTypeSize( psValue->sBuffer.usObjectType );
				for ( j = 0; j < max( 1, psValue->sBuffer.usLengthMax / usDataSize ); ++j )
				{
					INT i;
					for ( i = 0; i < max( 1, usDataSize / usElementSize ); ++i )
					{
						ULONG ulElement = 0;
						INT iOffset;
						if ( bInvertObject )
							iOffset = ( ( usDataSize / usElementSize ) - i - 1 ) * usElementSize;
						else
							iOffset = i * usElementSize;

						memcpy( &ulElement, &abyPDU[ usByteNumber + iOffset ], usElementSize );
						CondInvertValue( &ulElement, usElementSize, bInvertElement );
						if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
						{
							ULONG ulMasque = 0xFFFFFFFF;
							if ( usNumberOfBits == DEVIO_UNSIGNIFIANT_S )
								usNumberOfBits = 1;

							ulMasque = ~( ulMasque << usNumberOfBits );

							ulElement = ( ulElement >> usBitNumber ) & ulMasque;
						}

						memcpy( &((PBYTE)pbyArrayValue)[ i * usElementSize ], &ulElement, usElementSize );
					}
					usByteNumber += usDataSize;
					pbyArrayValue += usDataSize;
				}
				psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL;
			}
			break;

		case DEVIO_DATA_STRUCTURE:
			if ( usByteNumber >= 0 && usByteNumber <= usPDUSize - psValue->sBuffer.usLengthMax )
			{
				// on lit la taille maxi
				memcpy( psValue->sBuffer.pvData, &abyPDU[usByteNumber], psValue->sBuffer.usLengthMax );
				psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax;
			}
			else
			{
				// on pointe en dehors de la trame !!
				usErreur = DEVIO_TOO_SMALL;
			}
			break;

		case DEVIO_DATA_STRING:	
			if(strstr(pszParameters,"WCHAR") == 0)
			{
				usByteNumber = atoi(pszAddress);

				if((usByteNumber>=0) && (usByteNumber <= (usPDUSize - psValue->sBuffer.usLengthMax)))
				{
					// on lit la taille maxi
					memcpy(psValue->sBuffer.pvData,&abyPDU[usByteNumber],psValue->sBuffer.usLengthMax);
					psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax;
				}
				else
				{
					// on pointe en dehors de la trame !!
					usErreur = DEVIO_TOO_SMALL;
				}
			}
			else
			{
				usByteNumber = atoi(pszAddress);
				usLenString = psValue->sBuffer.usLengthMax/2;
				if((usByteNumber>=0) && (usByteNumber <= (usPDUSize - usLenString)))
				{
					pusWchar = (PUSHORT) DevIOMemAlloc(psValue->sBuffer.usLengthMax);
					for(usCmp = 0;usCmp < usLenString;usCmp++)
					{
						pusWchar[usCmp] = (USHORT) abyPDU[usByteNumber+usCmp];
					}
					memcpy(psValue->sBuffer.pvData,pusWchar,psValue->sBuffer.usLengthMax);
					psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax;
					DevIOMemFree((PCHAR) pusWchar);
				}
				else if(usByteNumber < usPDUSize)
				{
					usLenString = usPDUSize - usByteNumber;
					pusWchar = (PUSHORT) DevIOMemAlloc(usLenString*sizeof(USHORT));
					for(usCmp = 0;usCmp < usLenString;usCmp++)
					{
						pusWchar[usCmp] = (USHORT) abyPDU[usByteNumber+usCmp];
					}
					psValue->sBuffer.usLength = usLenString*2;
					memcpy(psValue->sBuffer.pvData,pusWchar,psValue->sBuffer.usLength);		
					DevIOMemFree((PCHAR) pusWchar);
				}
				else
				{
					// on pointe en dehors de la trame !!
					usErreur = DEVIO_TOO_SMALL;
				}

			}
			break;
	    }
	}
   
return (usErreur);
}

// cette fonction encode une donnée en fonction de son adresses//
// En fonction du type d'Entrée (BOOL-DOUBLE), la valeur est retournée
// Le décodage est soit de type INTEL (pf-PF) ou MOTOROLA (PF-pf)
// les adresses sont de type "RangOctet" ou "RangOctet/RangBit" ou "RangOctet/RangBit/NumberOfBit"
//
USHORT DevIOPDUEncodeData(BOOL bInvertElement,BOOL bInvertObject,BYTE abyPDU[],USHORT usPDUSize,
					   PSZ pszAddress,USHORT usTypeData,_DEVIO_VALUE sValue,
					   PUSHORT pusPDUSizeEncoded,PSZ pszParameters)
{
USHORT usErreur=DEVIO_OK;
USHORT usByteNumber; 
USHORT usBitNumber;  
USHORT usNumberOfBits;
USHORT usElementSize;
BYTE byMasque;
USHORT usLenString;
PUSHORT	pusWchar;	
PUCHAR  pucChar;
USHORT	usCmp;
USHORT  usDataSize = 0, usDataSizeInBits = 0;

	// Décoder l'adresse standard qui est sous la forme 
	//
	//			[EusByteNumber/usBitNumber/usNumberOfBits]
	//			E optionnel parmi B, W ou D ( Byte, Word, Double )
	//
	usErreur = DevIOPDUGetAddressIndex(pszAddress, usPDUSize,
							   &usByteNumber,  &usBitNumber, &usNumberOfBits, &usElementSize);
	
	if(!usErreur)
	{
		if(usByteNumber < usPDUSize)
		{
			*pusPDUSizeEncoded = usByteNumber; // au minimum..

			// c'est pour l'instant cohérent : en terme d'octets, on ne dépasse pas le PDU.
			switch(usTypeData)
			{
			case DEVIO_DATA_BOOL:
				{
					if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
					{
						USHORT usBit = usBitNumber, usOffset = 0;
						while ( usBit >= 8 )
						{
							usOffset += 1;
							usBit -= 8;
						}
						if ( bInvertElement )
						{
							usOffset = usElementSize - usOffset - 1;
						}

						byMasque = 1 << usBit;

						if ( sValue.b == FALSE ) 
						{
							// le bit est à 0
							abyPDU[ usByteNumber + usOffset ] &= ~byMasque;
						}
						else
						{
							//  le bit est à 1
							abyPDU[ usByteNumber + usOffset ] |= byMasque;
						}
					}
					else
					{
						// on encode sur un élément
						ULONG ulTmp = sValue.b;
						CondInvertValue( &ulTmp, usElementSize, bInvertElement );
						memcpy( &abyPDU[usByteNumber], &ulTmp, usElementSize );
					}
				}
				*pusPDUSizeEncoded += usElementSize; // codage sur un élément
				break;
			case DEVIO_DATA_DOUBLE:	
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_UINT:
			case DEVIO_DATA_INT:
			case DEVIO_DATA_ULONG:
			case DEVIO_DATA_LONG:
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
			case DEVIO_DATA_USHORT:
			case DEVIO_DATA_SHORT:   
				usDataSize = GetDataTypeSize( usTypeData );
				usDataSizeInBits = usDataSize * 8;
				if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
				{
					if ( usNumberOfBits != DEVIO_UNSIGNIFIANT_S )
						usDataSizeInBits = usBitNumber + usNumberOfBits;
					else
						usDataSizeInBits = usBitNumber + 1;
				}

				if ( 8 * usPDUSize >= 8 * usByteNumber + usDataSizeInBits )
				{
					ULONG ulTmp = sValue.ul, ulMasque = 0xffffffff;
					USHORT usNbBits = usNumberOfBits;
					INT i;

					// Mode paranoiaque : s'assurer que les bits non significatifs sont bien à zéro
					if ( usDataSize < 4 )
						memset( (PBYTE)&ulTmp + usDataSize, 0, 4 - usDataSize );
					// Fin mode paranoiaque
					if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
					{
						if ( usNbBits == DEVIO_UNSIGNIFIANT_S )
							usNbBits = 1;

						ulMasque = ~( ulMasque << usNbBits ) << usBitNumber;

						ulTmp = ( ulTmp << usBitNumber ) & ulMasque;

						CondInvertValue( &ulTmp, usElementSize, bInvertElement );
						CondInvertValue( &ulMasque, usElementSize, bInvertElement );

						for ( i = 0; i < usElementSize; ++i )
						{
							abyPDU[usByteNumber+i] &= ~((PBYTE)&ulMasque)[i];
							abyPDU[usByteNumber+i] |= ((PBYTE)&ulTmp)[i];
						}

						*pusPDUSizeEncoded += usElementSize;
					}
					else
					{
						for ( i = 0; i < usDataSize / usElementSize; ++i )
						{
							ULONG ulElement = 0;
							INT iOffset;
							if ( bInvertObject )
								iOffset = ( ( usDataSize / usElementSize ) - i - 1 ) * usElementSize;
							else
								iOffset = i * usElementSize;

							memcpy( &ulElement, &((PBYTE)&ulTmp)[i * usElementSize], usElementSize );
							CondInvertValue( &ulElement, usElementSize, bInvertElement );

							memcpy( &abyPDU[usByteNumber + iOffset], &ulElement, usElementSize );
						}

						*pusPDUSizeEncoded += usDataSize;
					}
				}
				else
				{
					// on pointe en dehors de la trame !!
					usErreur = DEVIO_TOO_SMALL;
				}
				break;
			case DEVIO_DATA_ARRAY:
				if( usByteNumber >= 0 && usByteNumber <= usPDUSize - sValue.sBuffer.usLength )
				{
					INT j;
					PBYTE pbyArrayValue = (PBYTE)sValue.sBuffer.pvData;
					usDataSize = GetDataTypeSize( sValue.sBuffer.usObjectType );
					for ( j = 0; j < max( 1, sValue.sBuffer.usLengthMax / usDataSize ); ++j )
					{
						ULONG ulTmp = 0UL, ulMasque = 0xffffffff;
						USHORT usNbBits = usNumberOfBits;
						INT i;

						memcpy( &ulTmp, pbyArrayValue, usDataSize );

						if ( usBitNumber != DEVIO_UNSIGNIFIANT_S )
						{
							if ( usNbBits == DEVIO_UNSIGNIFIANT_S )
								usNbBits = 1;

							ulMasque = ~( ulMasque << usNbBits ) << usBitNumber;

							ulTmp = ( ulTmp << usBitNumber ) & ulMasque;

							CondInvertValue( &ulTmp, usElementSize, bInvertElement );
							CondInvertValue( &ulMasque, usElementSize, bInvertElement );

							for ( i = 0; i < usElementSize; ++i )
							{
								abyPDU[usByteNumber+i] &= ~((PBYTE)&ulMasque)[i];
								abyPDU[usByteNumber+i] |= ((PBYTE)&ulTmp)[i];
							}

							*pusPDUSizeEncoded += usElementSize;
						}
						else
						{
							for ( i = 0; i < usDataSize / usElementSize; ++i )
							{
								ULONG ulElement = 0;
								INT iOffset;
								if ( bInvertObject )
									iOffset = ( ( usDataSize / usElementSize ) - i - 1 ) * usElementSize;
								else
									iOffset = i * usElementSize;

								memcpy( &ulElement, &((PBYTE)&ulTmp)[i * usElementSize], usElementSize );
								CondInvertValue( &ulElement, usElementSize, bInvertElement );

								memcpy( &abyPDU[usByteNumber + iOffset], &ulElement, usElementSize );
							}

							*pusPDUSizeEncoded += usDataSize;
						}

						usByteNumber += usDataSize;
						pbyArrayValue += usDataSize;
					}
				}
				else
				{
					sValue.sBuffer.usLength = 0;
					usErreur = DEVIO_TOO_SMALL;
				}
				break;
			case DEVIO_DATA_STRUCTURE:
				if( usByteNumber >= 0 && usByteNumber <= usPDUSize - sValue.sBuffer.usLength )
				{
					// on encode la taille
					memcpy(&abyPDU[usByteNumber],sValue.sBuffer.pvData,
						sValue.sBuffer.usLength);
					
					*pusPDUSizeEncoded += sValue.sBuffer.usLength;
				}
				else
				{
					// on pointe en dehors de la trame !!
					sValue.sBuffer.usLength = 0 ;
					usErreur = DEVIO_TOO_SMALL;
				}
				break;
			case DEVIO_DATA_STRING:	
				if(strstr(pszParameters,"WCHAR") == 0)
				{
					usByteNumber = atoi(pszAddress);

					if((usByteNumber>=0) && (usByteNumber <= (usPDUSize - sValue.sBuffer.usLength)))
					{
						// on encode la taille
						memcpy(&abyPDU[usByteNumber],sValue.sBuffer.pvData,
							sValue.sBuffer.usLength);
						
						*pusPDUSizeEncoded += sValue.sBuffer.usLength;
					}
					else
					{
						// on pointe en dehors de la trame !!
						sValue.sBuffer.usLength = 0 ;
						usErreur = DEVIO_TOO_SMALL;
					}
				}
				else
				{
					usByteNumber = atoi(pszAddress);
					usLenString = sValue.sBuffer.usLength/2;
					if((usByteNumber>=0) && (usByteNumber <= (usPDUSize - usLenString)))
					{
						pusWchar = (PUSHORT) sValue.sBuffer.pvData;
						pucChar = (PUCHAR) DevIOMemAlloc(usLenString);
						for(usCmp = 0;usCmp < usLenString;usCmp++)
						{
							pucChar[usCmp] = (UCHAR) pusWchar[usCmp];
						}

						memcpy(&abyPDU[usByteNumber],pucChar,
							usLenString);
						
						*pusPDUSizeEncoded += usLenString;

						DevIOMemFree(pucChar);

					}
					else
					{
						// on pointe en dehors de la trame !!
						sValue.sBuffer.usLength = 0 ;
						usErreur = DEVIO_TOO_SMALL;
					}

				}
				break;
			}
		}
		else
		{
			*pusPDUSizeEncoded = 0;
			usErreur = DEVIO_TOO_SMALL;
		}
	}
	else
	{
		*pusPDUSizeEncoded = 0;
	}

return (usErreur);
}

DEVIO_KIT USHORT DevIOPDUGetSizeObjetInByte(DEVIO_SRV_OBJECT sObject, PUSHORT pusPDUSizeEncoded)
{
USHORT usErreur= DEVIO_OK ;

	*pusPDUSizeEncoded  = 0 ;

	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			*pusPDUSizeEncoded += sizeof(BYTE); // codage sur un octet
			break;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			*pusPDUSizeEncoded += sizeof(BYTE); // codage sur un octet
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:   
			*pusPDUSizeEncoded += sizeof(USHORT);
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
			*pusPDUSizeEncoded += sizeof(ULONG);
			break;
		case DEVIO_DATA_FLOAT:
			*pusPDUSizeEncoded += sizeof(FLOAT);
			break;
		case DEVIO_DATA_DOUBLE:	
			*pusPDUSizeEncoded += sizeof(DOUBLE);
			break;
		case DEVIO_DATA_ARRAY:	
		case DEVIO_DATA_STRUCTURE:
			*pusPDUSizeEncoded += sObject.sValue.sBuffer.usLength;
			break;
		case DEVIO_DATA_STRING:	
			*pusPDUSizeEncoded += sObject.sValue.sBuffer.usLength;
			break;
		default:
			usErreur = DEVIO_BAD_CONFIG;
		}

return(usErreur);
}


DEVIO_KIT USHORT DevIOPDUGetSizePDUInByte(USHORT usPDUMaxSize,
									   PDEVIO_SRV_READWRITE psReadWriteData,
									   PUSHORT pusPDUSizeEncodedDecoded)
{
USHORT usErreur1;
USHORT usErreur = DEVIO_NO_DATA;
USHORT usCmp;
USHORT usByteNumber, usBitNumber, usNumberOfBits,usObjectSizeEncoded, usElementSize;
PCHAR pcStartAddress;
USHORT usPDUNumberOfBytes;

	*pusPDUSizeEncodedDecoded = 0 ;

	for(usCmp = 0 ; usCmp < psReadWriteData->usNumberOfData ; usCmp++)
	{
		pcStartAddress = strchr(psReadWriteData->sObject[usCmp].aucAddress,DEVIO_START_STANDARD_ADDRESS);

		if(pcStartAddress)
		{	
			// on se place derrière le '['
			pcStartAddress += 1 ;

			// quel est l'indice le plus grand exprimé dans les adresses des entités ?
			usErreur1 = DevIOPDUGetAddressIndex(pcStartAddress,	usPDUMaxSize,
												&usByteNumber, &usBitNumber, &usNumberOfBits, &usElementSize);

			// sur combien d'octets est codée la valeur ?
			DevIOPDUGetSizeObjetInByte(psReadWriteData->sObject[usCmp],	&usObjectSizeEncoded);

			usPDUNumberOfBytes = usByteNumber + usObjectSizeEncoded ;

			if(!usErreur1 && (usPDUNumberOfBytes > *pusPDUSizeEncodedDecoded) )
			{
				// mémoriser l'indice de l'octets le plus grands, décodé/encodé dans le PDU				
				*pusPDUSizeEncodedDecoded = usPDUNumberOfBytes  ;  
			}
			else
			{
				usErreur = usErreur1;
			}
		}
		else
		{
			usErreur = DEVIO_BAD_CONFIG ;
		}
	}

return(usErreur);
}


// cette fonction décode une donnée en fonction de son adresses//
// En fonction du type d'Entrée (BOOL-DOUBLE), la valeur est retournée
// Le décodage est soit de type INTEL (pf-PF) ou MOTOROLA (PF-pf)
// les adresses sont de type "[RangOctet]" ou "[RangOctet/RangBit]" ou "[RangOctet/RangBit/NumberOfBit]"
//
DEVIO_KIT USHORT DevIOPDUCommonDecodingOneObject(enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usPDUSize, BYTE abyPDU[], 
											 PDEVIO_SRV_OBJECT	psObject)
{
USHORT usErreur = DEVIO_BAD_CONFIG ;
UCHAR  acAddress[DEVIO_LEN_ADDRESS+1];
PCHAR  pcStartAddress,psStopAddress; 
	
	pcStartAddress = psStopAddress = NULL ; // vive CANAL Plus et le retour des NULL

	// on va travailler un peu l'adresse pour qu'elle parle.. ha ha ha..
	strcpy(acAddress,psObject->aucAddress);
		
	pcStartAddress = strchr(acAddress,DEVIO_START_STANDARD_ADDRESS);

	if(pcStartAddress)
	{	
		// on se place derrière le '['
		pcStartAddress += 1 ;
		psStopAddress = strchr(pcStartAddress,DEVIO_STOP_STANDARD_ADDRESS);

		if(psStopAddress)
		{
			// délimité l'adresse
			*psStopAddress = 0 ; // tant que c'est pas le moral qui est à zéro...
		}
	}

	if(pcStartAddress && psStopAddress)
	{
		if ( strstr( psObject->aucParameters, MOTO_CODING ) )
			usErreur = DevIOPDUDecodeData(usTypeCoding == DEVIO_PDU_MOTOROLA_CODING, TRUE, abyPDU,usPDUSize,pcStartAddress,
										psObject->usType, &(psObject->sValue), psObject->aucParameters);
		else
			usErreur = DevIOPDUDecodeData(usTypeCoding == DEVIO_PDU_MOTOROLA_CODING, FALSE, abyPDU,usPDUSize,pcStartAddress,
										psObject->usType, &(psObject->sValue), psObject->aucParameters);
	}
	else
	{
		// c'est pas une adresse standard...
		usErreur = DEVIO_BAD_PARAMETERS ;
	}

return(usErreur);
}

// cette fonction décode une trame en fonction des adresses spécifiée dans la demande de
// lecture. En fonction des types d'Entrées (BOOL..DOUBLE), les valeurs sont mises à jour.
//  
// Le décodage est soit de type INTEL (pf-PF) ou MOTOROLA (PF-pf)
// les adresses sont de type "RangOctet" ou "RangOctet/RangBit" ou "RangOctet/RangBit/NumberOfBit"
// 
DEVIO_KIT USHORT DevIOPDUCommonDecoding(enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usDevIOTypeIO,
											 USHORT usPDUSize,
											 BYTE abyPDU[],
											 PDEVIO_SRV_READWRITE psReadWriteData)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
BOOL  bMixteCoding = FALSE;
USHORT usTypCod = 0;

   usTypCod = usTypeCoding;

	for(usCmp = 0 ; usCmp < psReadWriteData->usNumberOfData ; usCmp++)
	{
		// on décode les informations du bloc de donnes de la trame reçue, en fonction
		// des types d'information et adresses spécifiées en configuration.
		// le décodage porte sur des entrées, des sorties ou des entrées sorties du bloc
		if((usDevIOTypeIO == DEVIO_MAX_IOTYPE) || 
		   (usDevIOTypeIO == psReadWriteData->sObject[usCmp].usTypeIO) )
		{
		   if(bMixteCoding)
			   TypeCoding(&usTypCod, psReadWriteData, usCmp);

			// on décode cette donnée en fonction de son adresse standard DEVIO
			psReadWriteData->sObject[usCmp].usState =
				 DevIOPDUCommonDecodingOneObject(usTypCod,
						usPDUSize, abyPDU, &(psReadWriteData->sObject[usCmp]) );

			if(psReadWriteData->sObject[usCmp].usState && !usErreur)
			{
				// dans l'erreur le premier état en NON OK...
				usErreur = psReadWriteData->sObject[usCmp].usState;
			}
		}
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOPDUCommonTransDecodingOneObject(
											enum e_DevioPDUCoding usTypeCoding,
											USHORT usDevIOObjectTypeInPDU, 
											USHORT usPDUSize,						
											BYTE abyPDU[],
											PDEVIO_SRV_OBJECT	psObject)
{
USHORT usErreur = DEVIO_BAD_CONFIG ;




return(usErreur);
}



DEVIO_KIT USHORT DevIOPDUCommonEncodingOneObject(
											 enum e_DevioPDUCoding usTypeCoding, 
											 DEVIO_SRV_OBJECT	sObject,
											 USHORT usPDUSize,
											 BYTE abyPDU[],
											 PUSHORT pusPDUSizeEncoded)
{
USHORT usErreur = DEVIO_BAD_CONFIG ;
UCHAR  acAddress[DEVIO_LEN_ADDRESS+1],acParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
PCHAR  pcStartAddress,psStopAddress; 
	
	pcStartAddress = psStopAddress = NULL ; // vive CANAL Plus et le retour des NULL

	// on va travailler un peu l'adresse pour qu'elle parle.. ha ha ha..
	strcpy(acAddress,sObject.aucAddress);
	strcpy(acParameters, sObject.aucParameters);
	
	pcStartAddress = strchr(acAddress,DEVIO_START_STANDARD_ADDRESS);

	if(pcStartAddress)
	{	
		// on se place derrière le '['
		pcStartAddress += 1 ;
	}

	if(pcStartAddress)
	{
		// trouvé le premier ']'
		psStopAddress = strchr(pcStartAddress,DEVIO_STOP_STANDARD_ADDRESS);

		if(psStopAddress)
		{
			// délimité l'adresse
			*psStopAddress = 0 ; // tant que c'est pas le moral qui est à zéro...
		}
	}

	if ( pcStartAddress && psStopAddress )
	{
		//Le bloc et/ou l'equipement peuvent etre au format INTEL mais la var en MOTO
		if ( strstr( acParameters, MOTO_CODING ) )
			usErreur = DevIOPDUEncodeData(usTypeCoding==DEVIO_PDU_MOTOROLA_CODING,TRUE,abyPDU,usPDUSize,pcStartAddress,
											sObject.usType, sObject.sValue,
											pusPDUSizeEncoded,acParameters);
		//Par defaut en INTEL
		else
			usErreur = DevIOPDUEncodeData(usTypeCoding==DEVIO_PDU_MOTOROLA_CODING,FALSE,abyPDU,usPDUSize,pcStartAddress,
											sObject.usType, sObject.sValue,
											pusPDUSizeEncoded,acParameters);
	}
	else
	{
		// c'est pas une adresse standard...
		usErreur = DEVIO_BAD_PARAMETERS;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOPDUCommonEncoding(enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usDevIOTypeIO,
											 PDEVIO_SRV_READWRITE psReadWriteData,
											 USHORT usPDUSize,
											 BYTE  abyPDU[],
											 PUSHORT pusPDUSizeEncoded)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
USHORT usPDUSizeEncoded=0;
BOOL  bMixteCoding = FALSE;
USHORT usTypCod = 0;

	*pusPDUSizeEncoded = 0 ; 

	usTypCod = usTypeCoding;

	// Trame mise à zero, pour régler le problème des champs de bits
	memset( abyPDU, 0, usPDUSize );

	for(usCmp = 0 ; usCmp < psReadWriteData->usNumberOfData ; usCmp++)
	{
		// on décode les informations du bloc de donnes de la trame reçue, en fonction
		// des types d'information et adresses spécifiées en configuration.
		// le décodage porte sur des entrées, des sorties ou des entrées sorties du bloc
		if((usDevIOTypeIO == DEVIO_MAX_IOTYPE) || 
		   (usDevIOTypeIO == psReadWriteData->sObject[usCmp].usTypeIO) )
		{
		   if(bMixteCoding)
			   TypeCoding(&usTypCod, psReadWriteData, usCmp);	

			// on décode cette donnée en fonction de son adresse standard DEVIO
			psReadWriteData->sObject[usCmp].usState =
				 DevIOPDUCommonEncodingOneObject(usTypCod,psReadWriteData->sObject[usCmp],
						usPDUSize, abyPDU,&usPDUSizeEncoded);

			*pusPDUSizeEncoded  = max(*pusPDUSizeEncoded,usPDUSizeEncoded);

			if(psReadWriteData->sObject[usCmp].usState && !usErreur)
			{
				// dans l'erreur le premier état en NON OK...
				usErreur = psReadWriteData->sObject[usCmp].usState;
			}
		}
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOPDUCommonTransEncodingOneObject(
											enum e_DevioPDUCoding usTypeCoding,
											USHORT usObjectTypeInPDU, 
											DEVIO_SRV_OBJECT	sObject,
											USHORT usPDUSize,
											BYTE abyPDU[],
											 PUSHORT pusPDUSizeEncoded)
{
USHORT usErreur = DEVIO_BAD_CONFIG ;

	*pusPDUSizeEncoded = 0 ;


return(usErreur);
}

DEVIO_KIT USHORT DevIOPDUDisorder(USHORT usPDUSize,BYTE abyPDU[],
										USHORT  usDisorderPDUMaxSize,
										PUSHORT pusDisorderPDUSize,BYTE abyDisorderPDU[])
{
USHORT usCmp,usTypeDisorder,usLenDisorder ;

	// par défaut
	*pusDisorderPDUSize = min(usPDUSize,usDisorderPDUMaxSize) ;
	memcpy(abyDisorderPDU, abyPDU, *pusDisorderPDUSize); 

	// crer un type de disturb...
	usTypeDisorder = (USHORT)(GetTickCount( ) % DEVIO_MAX_PDU_DISORDER_TYPE);

	// nombre des parasites
	if(usPDUSize > 1)
	{
		usLenDisorder = (USHORT)(GetTickCount( ) %  (ULONG)usPDUSize) ;
	}
	else
	{
		usLenDisorder = usPDUSize;
	}

	switch(usTypeDisorder)
	{
	case DEVIO_PDU_DISORDER_PARASITES_AMONT:
		for(usCmp = 0 ; usCmp < usLenDisorder ; usCmp++)
		{
			if(usCmp < *pusDisorderPDUSize)
			{
				// simulation de parasites...amont
				abyDisorderPDU[usCmp] = byPDUDisorderLastByte++;

				*pusDisorderPDUSize = min(usPDUSize,usDisorderPDUMaxSize) ;
				memcpy(abyDisorderPDU, abyPDU, *pusDisorderPDUSize); 
			}
			else
				break;
		}
		break;
	case DEVIO_PDU_DISORDER_PARASITES_AVAL:
		//
		for(usCmp = usPDUSize ; usCmp > usLenDisorder ; usCmp--)
		{
			// simulation de parasites...
			abyDisorderPDU[usCmp] = byPDUDisorderLastByte++;
		}

		break;
	case DEVIO_PDU_DISORDER_PERTE_AMONT:
		memcpy(abyDisorderPDU,&abyPDU[usLenDisorder],usPDUSize-usLenDisorder);
		*pusDisorderPDUSize  = usPDUSize-usLenDisorder ;
		break;
	case DEVIO_PDU_DISORDER_PERTE_AVAL:
		*pusDisorderPDUSize  = usPDUSize-usLenDisorder ;
		break;
	case DEVIO_PDU_DISORDER_REMPLACE_CARACTERES:
		 abyDisorderPDU[usLenDisorder] = byPDUDisorderLastByte++ ;
		break;
	default:
		// par défaut, la trame d'origine
		*pusDisorderPDUSize = min(usPDUSize,usDisorderPDUMaxSize) ;
		memcpy(abyDisorderPDU, abyPDU, *pusDisorderPDUSize); 
		break;
	}	
	
return(usTypeDisorder);
}

DEVIO_KIT PSZ DevIOTypeDisorder2Text(USHORT usTypeDisorder)
{
	switch(usTypeDisorder)
	{
	case DEVIO_PDU_DISORDER_PARASITES_AMONT:
		return("DEVIO_PDU_DISORDER_PARASITES_AMONT");
		break;
	case DEVIO_PDU_DISORDER_PARASITES_AVAL:
		return("DEVIO_PDU_DISORDER_PARASITES_AVAL");
		break;
	case DEVIO_PDU_DISORDER_PERTE_AMONT:
		return("DEVIO_PDU_DISORDER_PERTE_AMONT");
		break;
	case DEVIO_PDU_DISORDER_PERTE_AVAL:
		return("DEVIO_PDU_DISORDER_PERTE_AVAL");
		break;
	case DEVIO_PDU_DISORDER_REMPLACE_CARACTERES:
		return("DEVIO_PDU_DISORDER_REMPLACE_CARACTERES");
		break;
	default:
		return("DEVIO_PDU_DISORDER_??");
		break;
	}
}
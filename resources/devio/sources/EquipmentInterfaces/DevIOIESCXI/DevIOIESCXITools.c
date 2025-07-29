
//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIESCXITools.c					V1.O					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange SCXI. Cette interface permet le dialogue avec des  **/
/**	  modules SCXI de National Instruments.									 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------									     **/
/**		IE DevIO : DevIOIESCXI.exe + SCXI_DLL_C.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICNull.exe											 **/
/**																			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	17/03/2006	Création													 **/
/******************************************************************************/
#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>
#include <math.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESCXIGlobal.h"



BOOL DevIOSCXICtrlChangeForChan(SCXI_CHAN sChan, UCHAR ucValue, DOUBLE dValue, USHORT usState)
{
	BOOL	bChange = FALSE;
	DOUBLE	dDelta;

	if(sChan.usState != usState)
	{
		// Changement d'état
		bChange = TRUE;
	}
	else if(usState == DEVIO_OK)
	{
		switch(sChan.usIOType)
		{
			case SCXI_ETOR:
			case SCXI_STOR:
				// Changement de valeur ?
				if(sChan.ucValue != ucValue)
				{
					bChange = TRUE;
				}
				break;

			case SCXI_EANA:
			case SCXI_SANA:
			case SCXI_ETHT:
			case SCXI_ERTD:
				// Changement de valeur ?
				dDelta = fabs(sChan.dValue-dValue);
				if(dDelta >= sChan.dDelta)
				{
					bChange = TRUE;
				}
				break;
		}
	}

	return(bChange);
}


USHORT	DevIOSCXICreateFullChanName(PSZ		pszName,
									USHORT	usType,
									USHORT	usNumSC, 
									USHORT	usNumMod, 
									USHORT	usNumChan)
{
	USHORT	usError=DEVIO_OK;

	switch(usType)
	{
		case SCXI_ETOR:
		case SCXI_STOR:
			sprintf(pszName,"SC%dMod%d/port0/line%d", usNumSC, usNumMod, usNumChan);
			break;

		case SCXI_EANA:
		case SCXI_ETHT:
		case SCXI_ERTD:
			sprintf(pszName,"SC%dMod%d/ai%d", usNumSC, usNumMod, usNumChan);
			break;

		case SCXI_SANA:
			sprintf(pszName,"SC%dMod%d/ao%d", usNumSC, usNumMod, usNumChan);
			break;

		default:
			usError=DEVIO_NO_OK;
			break;
	}
	
	return(usError);
}


USHORT	DevIOSCXICheckAddSPRM(PSZ		pszAddress,
						      PUSHORT	pusNumSC, 
						      PUSHORT	pusNumMod, 
						      PUSHORT	pusNumChan)
{
	USHORT	usError=DEVIO_NO_OK;
	CHAR	szAdd[DEVIO_LEN_ADDRESS+1];
	CHAR	*pToken;

	// Une adresse de paramétrage doit resperter le format suivant :
	// SPRM_<N°Chassis>_<N°Module+1>_<N°Canal>

	strcpy(szAdd, pszAddress);

	pToken = strtok(szAdd, "_\n");
	if(pToken)
	{
		if(!stricmp(pToken,"SPRM"))
		{
			pToken = strtok(NULL,"_\n");
			if(pToken)
			{
				*pusNumSC = (USHORT)atoi(pToken);

				pToken = strtok(NULL,"_\n");
				if(pToken)
				{
					*pusNumMod = (USHORT)atoi(pToken);

					pToken = strtok(NULL,"_\n");
					if(pToken)
					{
						*pusNumChan = (USHORT)atoi(pToken);
						usError = DEVIO_OK;
					}
				}
			}
		}
		   
	}

	return usError;
}



USHORT	DevIOSCXICheckAddIO(PSZ		pszAddress,
						    PUSHORT	pusType,
						    PUSHORT	pusNumSC, 
						    PUSHORT	pusNumMod, 
						    PUSHORT	pusNumChan)
{
	USHORT	usError=DEVIO_NO_OK;
	CHAR	szAdd[DEVIO_LEN_ADDRESS+1];
	CHAR	*pToken;

	// Une adresse d'une entrée ou d'une sortie doit resperter le format suivant :
	// <Type>_<N°Chassis>_<N°Module+1>_<N°Canal>
	// avec Type = ETOR, STOR, EANA, SANA, ETHT ou ERTD

	strcpy(szAdd, pszAddress);

	pToken = strtok(szAdd, "_\n");
	if(pToken)
	{
		if(!stricmp(pToken,"ETOR") ||
		   !stricmp(pToken,"STOR") ||
		   !stricmp(pToken,"EANA") ||
		   !stricmp(pToken,"SANA") ||
		   !stricmp(pToken,"ETHT") ||
		   !stricmp(pToken,"ERTD") )
		{
			if(!stricmp(pToken,"ETOR"))
			{
				*pusType = SCXI_ETOR;
			}
			else if(!stricmp(pToken,"STOR"))
			{
				*pusType = SCXI_STOR;
			}
			else if(!stricmp(pToken,"EANA"))
			{
				*pusType = SCXI_EANA;
			}
			else if(!stricmp(pToken,"SANA"))
			{
				*pusType = SCXI_SANA;
			}
			else if(!stricmp(pToken,"ETHT"))
			{
				*pusType = SCXI_ETHT;
			}
			else if(!stricmp(pToken,"ERTD"))
			{
				*pusType = SCXI_ERTD;
			}

			pToken = strtok(NULL,"_\n");
			if(pToken)
			{
				*pusNumSC = (USHORT)atoi(pToken);

				pToken = strtok(NULL,"_\n");
				if(pToken)
				{
					*pusNumMod = (USHORT)atoi(pToken);

					pToken = strtok(NULL,"_\n");
					if(pToken)
					{
						*pusNumChan = (USHORT)atoi(pToken);
						usError = DEVIO_OK;
					}
				}
			}
		}
		   
	}

	return usError;
}

USHORT DevIOSearchKeyParameter(PSZ pszParametersString,PSZ pszKey)
{
	PSZ		pszParameter ;
	CHAR	pszAllParameters[MAX_PATH+1];
	USHORT	usErreur = DEVIO_NOT_FOUND;


	strcpy(pszAllParameters, pszParametersString);

	// rechercher la clé de type -XXXX
	pszParameter = strtok(pszAllParameters," \t\n");

	while(pszParameter && (usErreur==DEVIO_NOT_FOUND))
	{
		if(!stricmp(pszParameter,pszKey))
		{
			usErreur = DEVIO_OK;
		}
		else
		{
			pszParameter = strtok(NULL," \t\n");
		}
	}

	return(usErreur);
}


USHORT DevIOExtractParameterStr(PSZ pszParametersString,PSZ pszKey,
								PSZ pszParameterStr, ULONG ulSize)
{
	PSZ		pszParameter ;
	CHAR	pszAllParameters[MAX_PATH+1];
	USHORT	usErreur = DEVIO_NOT_FOUND;


	strcpy(pszAllParameters, pszParametersString);

	// rechercher la clé associé au paramètre, de type -XXXX
	pszParameter = strtok(pszAllParameters," \t\n");

	while(pszParameter && (usErreur==DEVIO_NOT_FOUND))
	{
		if(!stricmp(pszParameter,pszKey))
		{
			// On a trouvé la clé : le paramètre suit
			pszParameter = strtok(NULL," \t\n");
			if(pszParameter)
			{
				if(strlen(pszParameter)<ulSize)
				{
					strcpy(pszParameterStr, pszParameter);
					usErreur = DEVIO_OK;
				}
			}
		}
		else
		{
			pszParameter = strtok(NULL," \t\n");
		}
	}

	return(usErreur);
}

USHORT DevIOExtractParameterInt(PSZ pszParametersString,PSZ pszKey,
								PINT piParameter)
{
	PSZ		pszParameter ;
	CHAR	pszAllParameters[MAX_PATH];
	USHORT	usErreur = DEVIO_NOT_FOUND;


	strcpy(pszAllParameters, pszParametersString);

	// rechercher la clé associé au paramètre, de type -XXXX
	pszParameter = strtok(pszAllParameters," \t\n");

	while(pszParameter && (usErreur==DEVIO_NOT_FOUND))
	{
		if(!strcmp(pszParameter,pszKey))
		{
			// On a trouvé la clé : le paramètre suit
			pszParameter = strtok(NULL," \t\n");
			if(pszParameter)
			{
				*piParameter = atoi(pszParameter);
				usErreur = DEVIO_OK;
			}
		}
		else
		{
			pszParameter = strtok(NULL," \t\n");
		}
	}

	return(usErreur);
}



USHORT	DevIOSCXIExtractParamES (PSZ			 pszParamString,
								 USHORT			 usTypeES,
								 PSCXI_PARAMCHAN psParameters)
{
	USHORT			usError = DEVIO_OK;
	CHAR			szParameter[20];


	memset(psParameters,0,sizeof(SCXI_PARAMCHAN));

	switch(usTypeES)
	{
		case SCXI_ETOR:
		case SCXI_STOR:
			// Entrée TOR
			// Pas de paramètre
			break;

		case SCXI_EANA:
			// Entrée ANA

			// Type d'entrée ANA ?
			psParameters->ulTypeAna = SCXI_DEFAULT_TYPE_EANA; 

			psParameters->dRate = SCXI_DEFAULT_RATE;

			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_TYPE_ANA, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "V") || !stricmp(szParameter, "T"))
				{
					// de type Tension
					psParameters->ulTypeAna = SCXI_AI_VOLTAGE;
				}
				else if(!stricmp(szParameter, "I") || !stricmp(szParameter, "C"))
				{
					// de type Courant
					psParameters->ulTypeAna = SCXI_AI_CURRENT;
				}
			}

			if(psParameters->ulTypeAna == SCXI_AI_CURRENT)
			{
				// Localisation de la résistance de shunt ?
				psParameters->dParam1 = SCXI_DEFAULT_SHUNT_RESISTOR_LOCATION;
				if(!DevIOExtractParameterStr(pszParamString,
											 SCXI_KEY_SHUNT_RESISTOR_LOCATION, szParameter, sizeof(szParameter)))
				{
					if(!stricmp(szParameter, "EXT"))
					{
						psParameters->dParam1 = SCXI_EXTERNAL_SHUNT_RESISTOR;
					}
					else if(!stricmp(szParameter, "INT"))
					{
						psParameters->dParam1 = SCXI_INTERNAL_SHUNT_RESISTOR;
					}
				}
				// Valeur de la résistance de shunt ?
				psParameters->dParam2 = SCXI_DEFAULT_SHUNT_RESISTOR_VALUE;
				if(!DevIOExtractParameterStr(pszParamString,
											 SCXI_KEY_SHUNT_RESISTOR_VALUE, szParameter, sizeof(szParameter)))
				{
						psParameters->dParam2 = (double)atoi(szParameter);
				}
			}
			break;

		case SCXI_SANA:
			// Sortie ANA

			// Type de sortie ANA ?
			psParameters->ulTypeAna = SCXI_DEFAULT_TYPE_SANA; 

			psParameters->dRate = SCXI_DEFAULT_RATE;

			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_TYPE_ANA, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "V") || !stricmp(szParameter, "T"))
				{
					// de type Tension
					psParameters->ulTypeAna = SCXI_AO_VOLTAGE;
				}
				else if(!stricmp(szParameter, "I") || !stricmp(szParameter, "C"))
				{
					// de type Courant
					psParameters->ulTypeAna = SCXI_AO_CURRENT;
				}
			}
			break;

		case SCXI_ETHT:
			// Entrée ANA de type thermocouple
			psParameters->ulTypeAna = SCXI_AI_THERMO_CPL;

			psParameters->dRate = SCXI_DEFAULT_RATE;

			// Type Thermocouple ?
			psParameters->dParam1 = SCXI_DEFAULT_TC_TYPE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_TC_TYPE, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "J"))
				{
					psParameters->dParam1 = SCXI_TC_J;
				}
				else if(!stricmp(szParameter, "K"))
				{
					psParameters->dParam1 = SCXI_TC_K;
				}
				else if(!stricmp(szParameter, "N"))
				{
					psParameters->dParam1 = SCXI_TC_N;
				}
				else if(!stricmp(szParameter, "R"))
				{
					psParameters->dParam1 = SCXI_TC_R;
				}
				else if(!stricmp(szParameter, "S"))
				{
					psParameters->dParam1 = SCXI_TC_S;
				}
				else if(!stricmp(szParameter, "T"))
				{
					psParameters->dParam1 = SCXI_TC_T;
				}
				else if(!stricmp(szParameter, "B"))
				{
					psParameters->dParam1 = SCXI_TC_B;
				}
				else if(!stricmp(szParameter, "E"))
				{
					psParameters->dParam1 = SCXI_TC_E;
				}
			}

			// Source CJC ?
			psParameters->dParam2 = SCXI_DEFAULT_CJC_SOURCE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_CJC_SOURCE, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "BUILT"))
				{
					psParameters->dParam2 = SCXI_CJC_BUILT;
				}
				else if(!stricmp(szParameter, "CONST"))
				{
					psParameters->dParam2 = SCXI_CJC_CONST;
				}
				else if(!stricmp(szParameter, "CHAN"))
				{
					psParameters->dParam2 = SCXI_CJC_CHAN;
				}
			}

			// Valeur CJC ?
			psParameters->dParam3 = SCXI_DEFAULT_CJC_VALUE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_CJC_VALUE, szParameter, sizeof(szParameter)))
			{
				psParameters->dParam3 = (double)atoi(szParameter);
			}

			// Canal CJC ?
			strcpy(psParameters->szParam, SCXI_DEFAULT_CJC_CHANNEL);
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_CJC_CHANNEL, szParameter, sizeof(szParameter)))
			{
				if(strlen(szParameter) < sizeof(psParameters->szParam))
				{
					strcpy(psParameters->szParam, szParameter);
				}
			}

			break;

		case SCXI_ERTD:
			// Entrée ANA de type RTD
			psParameters->ulTypeAna = SCXI_AI_RTD;

			// Vitesse d'échantillonage (en Hz)
			psParameters->dRate = SCXI_DEFAULT_RATE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_RATE, szParameter, sizeof(szParameter)))
			{
				psParameters->dRate = (double)atol(szParameter);
			}

			// Nombre d'échantillons à relever par voie et par lecture
			psParameters->ulNbSamples = SCXI_DEFAULT_NB_SAMPLES;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_NB_SAMPLES, szParameter, sizeof(szParameter)))
			{
				psParameters->ulNbSamples = atol(szParameter);
			}

			// Le Gain
			psParameters->dGain = SCXI_DEFAULT_GAIN;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_GAIN, szParameter, sizeof(szParameter)))
			{
				psParameters->dGain = (double)atol(szParameter);
			}

			// La fréquence de filtrage
			psParameters->dFilterFreq = SCXI_DEFAULT_FILTER_FREQUENCY;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_FILTER_FREQUENCY, szParameter, sizeof(szParameter)))
			{
				psParameters->dFilterFreq = (double)atol(szParameter);
			}

			// Type RTD ?
			psParameters->dParam1 = SCXI_DEFAULT_RTD_TYPE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_RTD_TYPE, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "PT3750"))
				{
					psParameters->dParam1 = SCXI_PT3750;
				}
				else if(!stricmp(szParameter, "PT3851"))
				{
					psParameters->dParam1 = SCXI_PT3851;
				}
				else if(!stricmp(szParameter, "PT3911"))
				{
					psParameters->dParam1 = SCXI_PT3911;
				}
				else if(!stricmp(szParameter, "PT3916"))
				{
					psParameters->dParam1 = SCXI_PT3916;
				}
				else if(!stricmp(szParameter, "PT3920"))
				{
					psParameters->dParam1 = SCXI_PT3920;
				}
				else if(!stricmp(szParameter, "PT3928"))
				{
					psParameters->dParam1 = SCXI_PT3928;
				}
			}

			// WIRE ?
			psParameters->dParam2 = SCXI_DEFAULT_WIRE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_WIRE, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "2"))
				{
					psParameters->dParam2 = SCXI_2WIRE;
				}
				else if(!stricmp(szParameter, "3"))
				{
					psParameters->dParam2 = SCXI_3WIRE;
				}
				else if(!stricmp(szParameter, "4"))
				{
					psParameters->dParam2 = SCXI_4WIRE;
				}
			}

			// Excitation ?
			psParameters->dParam3 = SCXI_DEFAULT_EXCITATION_TYPE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_EXCITATION_TYPE, szParameter, sizeof(szParameter)))
			{
				if(!stricmp(szParameter, "EXT"))
				{
					psParameters->dParam3 = SCXI_EXTERNAL_EXCITATION;
				}
				else if(!stricmp(szParameter, "INT"))
				{
					psParameters->dParam3 = SCXI_INTERNAL_EXCITATION;
				}
				else if(!stricmp(szParameter, "NO"))
				{
					psParameters->dParam3 = SCXI_NONE_EXCITATION;
				}
			}

			// Courant d'excitation ?
			psParameters->dParam4 = SCXI_DEFAULT_EXCITATION_VALUE;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_EXCITATION_VALUE, szParameter, sizeof(szParameter)))
			{
				psParameters->dParam4 = (double)atoi(szParameter)/1000;
			}

			// R0 ?
			psParameters->dParam5 = SCXI_DEFAULT_R0;
			if(!DevIOExtractParameterStr(pszParamString,
										 SCXI_KEY_R0, szParameter, sizeof(szParameter)))
			{
				psParameters->dParam5 = (double)atoi(szParameter);
			}
			break;

		default:
			// Type d'entrée inconnu
			usError = DEVIO_NO_OK;
			break;

	}

	if(usError == DEVIO_OK)
	{
		switch(usTypeES)
		{
			case SCXI_ETOR:
			case SCXI_STOR:
				break;

			case SCXI_EANA:
			case SCXI_SANA:
			case SCXI_ETHT:
			case SCXI_ERTD:

				if(usTypeES == SCXI_EANA || usTypeES == SCXI_SANA)
				{
					// COURANT ou TENSION (entrée ou sortie)

					// Valeur max ?
					if(!DevIOExtractParameterStr(pszParamString,
												 SCXI_KEY_MAX, szParameter, sizeof(szParameter)))
					{
						if(psParameters->ulTypeAna == SCXI_AI_VOLTAGE || psParameters->ulTypeAna == SCXI_AO_VOLTAGE)
						{
							// V max en Volt
							psParameters->dValMax = (double)atoi(szParameter);
						}
						else // (SCXI_AI_CURRENT ou SCXI_AO_CURRENT)
						{
							// I max en A
							psParameters->dValMax = (double)atoi(szParameter)/1000;
						}
					}
					else
					{
						if(psParameters->ulTypeAna == SCXI_AI_VOLTAGE || psParameters->ulTypeAna == SCXI_AO_VOLTAGE)
						{
							// V max par défaut
							psParameters->dValMax = SCXI_DEFAULT_VOLTAGE_MAX;
						}
						else // (SCXI_AI_CURRENT ou SCXI_AO_CURRENT)
						{
							// I max par défaut
							psParameters->dValMax = SCXI_DEFAULT_CURRENT_MAX;
						}
					}

					// Valeur min ?
					if(!DevIOExtractParameterStr(pszParamString,
												 SCXI_KEY_MIN, szParameter, sizeof(szParameter)))
					{
						if(psParameters->ulTypeAna == SCXI_AI_VOLTAGE || psParameters->ulTypeAna == SCXI_AO_VOLTAGE)
						{
							// V min en Volt
							psParameters->dValMin = (double)atoi(szParameter);
						}
						else // (SCXI_AI_CURRENT ou SCXI_AO_CURRENT)
						{
							// I min en A
							psParameters->dValMin = (double)atoi(szParameter)/1000;
						}
					}
					else
					{
						if(psParameters->ulTypeAna == SCXI_AI_VOLTAGE || psParameters->ulTypeAna == SCXI_AO_VOLTAGE)
						{
							// V min par défaut
							psParameters->dValMin = SCXI_DEFAULT_VOLTAGE_MIN;
						}
						else // (SCXI_AI_CURRENT ou SCXI_AO_CURRENT)
						{
							// I min par défaut
							psParameters->dValMin = SCXI_DEFAULT_CURRENT_MIN;
						}
					}
				}
				else
				{
					// TEMPERATURE (entrée)

					// Valeur max ?
					psParameters->dValMax = SCXI_DEFAULT_TEMP_MAX;
					if(!DevIOExtractParameterStr(pszParamString,
												 SCXI_KEY_MAX, szParameter, sizeof(szParameter)))
					{
						// T max en °C
						psParameters->dValMax = (double)atoi(szParameter);
					}

					// Valeur min ?
					psParameters->dValMin = SCXI_DEFAULT_TEMP_MIN;
					if(!DevIOExtractParameterStr(pszParamString,
												 SCXI_KEY_MIN, szParameter, sizeof(szParameter)))
					{
						// T max en °C
						psParameters->dValMin = (double)atoi(szParameter);
					}
				}
		}

	}
	return(usError);
}

USHORT	DevIOSCXIExtractParamRamp(PSZ			  pszParamString,
								  PBOOL			  pbRun,
								  PSCXI_PARAMRAMP psParamRamp)
{
	USHORT			usError = DEVIO_OK;
	CHAR			szParameter[20];

	// La chaîne de paramètres doit contenir "-RAMP"
	if(!DevIOSearchKeyParameter(pszParamString, SCXI_KEY_RAMP))
	{
		// Recherche de l'activation
		if(!DevIOExtractParameterStr(pszParamString,
									 SCXI_KEY_ACTIVATION,
									 szParameter, sizeof(szParameter)))
		{
			if(!stricmp(szParameter,"1"))
			{
				*pbRun = TRUE;

				// Un délai doit être indiqué
				if(!DevIOExtractParameterStr(pszParamString,
											 SCXI_KEY_DELAY,
											 szParameter, sizeof(szParameter)))
				{
					psParamRamp->dDelay = (DOUBLE)atol(szParameter);
				}
				else
				{
					// Il manque le delai
					usError = DEVIO_NO_OK;
				}
			}
			else
			{
				*pbRun = FALSE;
			}
		}
		else
		{
			// Il manque l'activation
			usError = DEVIO_NO_OK;
		}
	}
	else
	{
		// C'est pas les paramètres d'une rampe
		usError = DEVIO_NO_OK;
	}

	if(usError)
	{
		DevIOScreenMsg(DEVIO_SCR_RED," <%s> INCORRECT \n",pszParamString);
	}

	return (usError);
}

USHORT	DevIOSCXIExtractParamPID(PSZ			pszParamString,
								 USHORT			usInputIndEq,
								 PBOOL			pbRun,
								 PSCXI_PARAMPID psParamPID)
{
	USHORT			usError = DEVIO_OK;
	CHAR			szParameter[20];
	USHORT			usTypeIO;
	USHORT			usNumSC;
	USHORT			usNumMod;
	USHORT			usNumChan;

	// La chaîne de paramètres doit contenir "-PID"
	if(!DevIOSearchKeyParameter(pszParamString, SCXI_KEY_PID))
	{
		// Recherche de l'activation
		if(!DevIOExtractParameterStr(pszParamString,
									 SCXI_KEY_ACTIVATION,
									 szParameter, sizeof(szParameter)))
		{
			if(!stricmp(szParameter,"1"))
			{
				*pbRun = TRUE;

				// Une bande proportionnelle doit être indiquée
				if(!DevIOExtractParameterStr(pszParamString,
											 SCXI_KEY_PBAND,
											 szParameter, sizeof(szParameter)))
				{
					psParamPID->dPBand = (DOUBLE)atol(szParameter);

					// Un temps d'intégration doit être indiqué
					if(!DevIOExtractParameterStr(pszParamString,
												 SCXI_KEY_ITIME,
												 szParameter, sizeof(szParameter)))
					{
						psParamPID->dITime = (DOUBLE)atol(szParameter);

						// Un temps de dérivation doit être indiqué
						if(!DevIOExtractParameterStr(pszParamString,
													 SCXI_KEY_DTIME,
													 szParameter, sizeof(szParameter)))
						{
							psParamPID->dDTime = (DOUBLE)atol(szParameter);

							// Une entrée doit être spécifiée (par son adresse)
							if(!DevIOExtractParameterStr(pszParamString,
														 SCXI_KEY_INPUT,
														 szParameter, sizeof(szParameter)))
							{
								// Cette entrée doit exister et être de type EANA, ETHT ou ERTD
								if(!DevIOSCXICheckAddIO(szParameter,
						   								&usTypeIO, &usNumSC,&usNumMod,&usNumChan))
								{
									if(usTypeIO == SCXI_EANA ||
									   usTypeIO == SCXI_ETHT ||
									   usTypeIO == SCXI_ERTD )
									{
										// retrouvons les indices pour l'INPUT !!!
										// Recherche de l'indice du châssis
										if(!DevIOSCXISearchSC(usInputIndEq, usNumSC, &psParamPID->usInputIndSC))
										{
											// Recherche de l'indice du module
											if(!DevIOSCXISearchMod(usInputIndEq, psParamPID->usInputIndSC, usNumMod, 
												                   &psParamPID->usInputIndMod))
											{
												// Recherche de l'indice du canal
												if(!DevIOSCXISearchChan(usInputIndEq, psParamPID->usInputIndSC, 
													                    psParamPID->usInputIndMod, usNumChan, 
																		&psParamPID->usInputIndChan))
												{
													// C'est OK
												}
												else
												{
													// Le canal de l'INPUT n'est pas trouvé
													usError = DEVIO_NO_OK;
												}
											}
											else
											{
												// Le module de l'INPUT n'est pas trouvé
												usError = DEVIO_NO_OK;
											}
										}
										else
										{
											// Le châssis de l'INPUT n'est pas trouvé
											usError = DEVIO_NO_OK;
										}
									}
									else
									{
										// C'est pas une entrée ana
										usError = DEVIO_NO_OK;
									}
								}
								else
								{
									// L'adresse de l'info spécifiée n'est pas correcte
									usError = DEVIO_NO_OK;
								}

							}
							else
							{
								// Il manque l'entrée
								usError = DEVIO_NO_OK;
							}
						}
						else
						{
							// Il manque le Td
							usError = DEVIO_NO_OK;
						}
					}
					else
					{
						// Il manque le Ti
						usError = DEVIO_NO_OK;
					}
				}
				else
				{
					// Il manque la bande proportionnelle
					usError = DEVIO_NO_OK;
				}
			}
			else
			{
				*pbRun = FALSE;
			}
		}
		else
		{
			// Il manque l'activation
			usError = DEVIO_NO_OK;
		}
	}
	else
	{
		// C'est pas les paramètres d'un PID
		usError = DEVIO_NO_OK;
	}

	if(usError)
	{
		DevIOScreenMsg(DEVIO_SCR_RED," <%s> INCORRECT\n",pszParamString);
	}

	return (usError);
}

DOUBLE	DevIOSCXIValueInUnit(DOUBLE dValueInPercent, DOUBLE dMax, DOUBLE dMin)
{
	return(((dMax-dMin)*dValueInPercent/100)+dMin);
}

DOUBLE	DevIOSCXIValueInPercent(DOUBLE dValueInUnit, DOUBLE dMax, DOUBLE dMin)
{
	return((dValueInUnit-dMin)/(dMax-dMin)*100);
}


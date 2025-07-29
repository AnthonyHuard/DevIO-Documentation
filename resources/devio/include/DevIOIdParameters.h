//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIdParam.H		V7.0									 **/
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier interface applicative	pour VISUAL C++ Microsoft WINDOWS	     **/
/**																		     **/
/**   Le fichier doit être inclu dans le logiciel source qui intègre le      **/
/**   les appels aux fonctions	de l'API DEVIO							     **/
/**																		     **/
/**   Définition des ID des paramètres suplémentaires sujets à				 **/
/**   l'auto découverte et l'import											 **/
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2008			 **/
/**--------------------------------------------------------------------------**/																	

typedef enum e_DevioIdParameters{
	DEVIO_ID_PARAMETER_DESCRIPTION = 1,				// 1
	DEVIO_ID_PARAMETER_SOFTWARE_VERSION,			// 2
	DEVIO_ID_PARAMETER_NUMBER_OF_IO,				// 3
	DEVIO_ID_PARAMETER_TEST_CALL_PERIODICITY,		// 4
	DEVIO_ID_PARAMETER_TEST_CALL_ONOFF,				// 5
	DEVIO_ID_PARAMETER_SUMMER_WINTER_TIME_ONOFF,	// 6
	DEVIO_ID_PARAMETER_MINIMUM_ELEC,				// 7
	DEVIO_ID_PARAMETER_MAXIMUM_ELEC,				// 8
	DEVIO_ID_PARAMETER_UNIT,						// 9
	DEVIO_ID_PARAMETER_LOW_STATE,					// 10
	DEVIO_ID_PARAMETER_HIGHT_STATE,					// 11
	DEVIO_ID_PARAMETER_NORMAL_STATE,				// 12
	DEVIO_ID_PARAMETER_MINIMUM_PHYS,				// 13
	DEVIO_ID_PARAMETER_MAXIMUM_PHYS,				// 14
	DEVIO_ID_PARAMETER_COEFFICIENT,					// 15
	DEVIO_ID_PARAMETER_MAX							
}DEVIO_ID_DISCOVERY_PARAMETER;
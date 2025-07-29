/***E0***********************************************************************
 *																			*
 *		Affaire : DEVIO														*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Wit-Net						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevioWitNet.h							*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 09/02/2005								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier comprend définitions du module                *
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine							  | *
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/2005	  |   0.00	|	BG	 | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************/

#ifndef _WITNET_H
	#define _WITNET_H

// Log file
#define DEVIO_ANALYSER "DevIoAnalyser"
#define DEVIO_PREFIXE_LOG		"-LOG"
#define DEVIO_DEFAULT_LOG_SIZE	0xffffffff	

#define LEN_BUFFER_LPDU			1024 

#define DEVIOIEWIT_MAX_CHANNEL		640				// une IE peut géréer jusqu'à 64 voies en parallèle
#define WIT_RESOLUTION_TIMER	100	// Timer à 100 ms
#define DEFAULT_TIMEOUT	10000		// ED le 12/12/2007 : Attention en 1200/75 bauds, cela peut prendre 6 secondes...

#define DEVIO_SCR_STATE_MACHINE FOREGROUND_GREEN | FOREGROUND_RED | BACKGROUND_BLUE
#define DEVIO_SCR_STATE_MACHINE2 FOREGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED


// conf adresse 
// version 3.6
#define WIT_ADR_ACCES_SYSTEME	"ACCES"		// Code d'acces du systeme
#define WIT_ADR_CODE_ACCES	"CODE_ACCES"		// code d'acces
#define WIT_ADR_NIVEAU_ACCES	"NIVEAU_ACCES"		// niveau d'acces
#define WIT_ADR_ZONE_A_ACCES	"ZONE_A"		// zone A
#define WIT_ADR_ZONE_B_ACCES	"ZONE_B"		// zone B
#define WIT_ADR_ZONE_C_ACCES	"ZONE_C"		// zone C
#define WIT_ADR_ZONE_D_ACCES	"ZONE_D"		// zone D
#define WIT_ADR_ZONE_E_ACCES	"ZONE_E"		// zone E
#define WIT_ADR_ZONE_F_ACCES	"ZONE_F"		// zone F
#define WIT_ADR_ZONE_G_ACCES	"ZONE_G"		// zone G
#define WIT_ADR_ZONE_H_ACCES	"ZONE_H"		// zone H
#define WIT_LEN_CODE_ACCES 8
#define WIT_LEN_CODE_ACCES_EASY 15
#define WIT_LEN_USER_ACCES_EASY 63

#define WIT_ADR_APPLIC "APPLIC"
#define WIT_ADR_APPLIC_PORT "PORT"
#define WIT_ADR_APPLIC_REPONSE	"APPLIC="	// rep applic
#define WIT_ADR_APPLIC_NUM "NUM_APPLICATION"
#define WIT_ADR_APPLIC_LIB "LIBELLE_APPLICATION"

#define WIT_ADR_ACTIF	"ACTIF"				// demande etat d'un lien
#define WIT_ADR_ACTIF_REPONSE	"ACTIF="	// rep actif
#define WIT_ADR_ETAT_ACTIF "ETAT_LIEN"
#define WIT_ADR_RESSOURCE_ACTIF "LIEN"

#define WIT_ADR_D "D"
#define WIT_ADR_D_JOUR "JOUR"
#define WIT_ADR_D_MOIS "MOIS"
#define WIT_ADR_D_ANNEE "ANNEE"
#define WIT_ADR_D_HEURE "HEURE"
#define WIT_ADR_D_MINUTE "MINUTE"
#define WIT_ADR_D_SECONDE "SECONDE"
#define WIT_ADR_D_REPONSE	"D="	// rep D

#define WIT_ADR_DATE "DATE"

#define WIT_ADR_E "E"			// etat
#define WIT_ADR_E_REPONSE "E="
#define WIT_ADR_MODE_E "MODE_RESSOURCE_E"
#define WIT_ADR_CODE_E "CODE_ETAT_E"
#define WIT_ADR_RESSOURCE_E "ETAT_RESSOURCE_E"
#define WIT_ADR_TYPE_RESSOURCE_E "TYPE_RESSOURCE_E"

#define WIT_ADR_ETAT "ETAT"
#define WIT_ADR_ETAT_REPONSE "ETAT="
#define WIT_ADR_NUM_RESSOURCE_ETAT "NUM_RESS_ETAT"
#define WIT_ADR_CODE_ETAT "CODE_ETAT"
#define WIT_NAME_RESSOURCE_ETAT "E"
#define WIT_ADR_RESSOURCE_ETAT "ETAT_RESSOURCE"

#define WIT_NAME_RESSOURCE_AL_SEUIL_BAS	  "N"
#define WIT_NAME_RESSOURCE_AL_SEUIL_HAUT  "X"

#define WIT_ADR_RESSOURCE_AL_SEUIL_BAS "ALARM_MIN_RESSOURCE"
#define WIT_ADR_RESSOURCE_AL_SEUIL_HAUT "ALARM_MAX_RESSOURCE"

#define WIT_ADR_ETATN "ETATN"

#define WIT_ADR_EVAL "EVAL"

#define WIT_ADR_EXT	"EXT"				// demande infos sur une extention
#define WIT_ADR_EXT_REPONSE	"EXT="	// rep actif
#define WIT_ADR_NUM_EXT	"NUM_EXTENSION"		// numero de l'extention		
#define WIT_ADR_NUM_SERIE_EXT	"NUM_SERIE_EXTENSION"		// numero de serie de l'extention		
#define WIT_ADR_NB_DI_EXT	"NB_DI_EXTENSION"		// 
#define WIT_ADR_NB_DO_EXT	"NB_DO_EXTENSION"		// 
#define WIT_ADR_NB_AI_EXT	"NB_AI_EXTENSION"		// 
#define WIT_ADR_NB_AO_EXT	"NB_AO_EXTENSION"		// 
#define WIT_ADR_NB_UART_EXT	"NB_UART_EXTENSION"		// 
#define WIT_ADR_NB_DIVERS_EXT	"NB_DIVERS_EXTENSION"		// 
#define WIT_ADR_NUM_VERSION_EXT	"NUM_VERSION_EXTENSION"		// 
#define WIT_ADR_ETAT_EXT	"ETAT_EXTENSION"		// 
#define WIT_ADR_ETAT_LIB_EXT	"LIBELLE_ETAT_EXTENSION"		// 

#define WIT_ADR_I	"I"				// demande identite
#define WIT_ADR_I_REPONSE	"I="	// rep identite
#define WIT_ADR_APP_I "IDENTITE_I"
#define WIT_ADR_TYPE_APP_I "TYPE_EQT_I"
#define WIT_ADR_VERSION_LOG_I "VERSION_SOFT_I"
#define WIT_ADR_NUM_TEL_I "TELEPH_ADR"
#define WIT_ADR_NUM_ID_I "IDENTIFIANT_SITE"
#define WIT_ADR_NUM_SERIE_I "NUM_SERIE"
#define WIT_ADR_TYPE_APP_LIB_I "LIBELLE_EQT_I"

#define WIT_ADR_IDENT	"IDENT"				// demande identite
#define WIT_ADR_IDENT_REPONSE	"IDENT="	// rep identite
#define WIT_ADR_IDENT_APP "IDENTITE_IDENT"
#define WIT_ADR_TYPE_APP "TYPE_EQT_IDENT"
#define WIT_ADR_VERSION_LOG "VERSION_SOFT_IDENT"
#define WIT_ADR_TYPE_APP_LIB "LIBELLE_EQT_IDENT"

#define WIT_ADR_MEMOIRE	"MEMOIRE"			// demande etat enregistrement ou non
#define WIT_ADR_MEMOIRE_LECTURE	"MEMOIRE?"	

#define WIT_ADR_MODEM	"MODEM"				// demande etat modem
#define WIT_ADR_MODEM_REPONSE	"MODEM="	// rep modem
#define WIT_ADR_MODEM_PHASE "PHASE_MODEM"
#define WIT_ADR_MODEM_ETAT "ETAT_MODEM"
#define WIT_ADR_MODEM_MODE "MODE_MODEM"
#define WIT_ADR_MODEM_PHASE_LIB "LIBELLE_PHASE_MODEM"
#define WIT_ADR_MODEM_ETAT_LIB "LIBELLE_ETAT_MODEM"
#define WIT_ADR_MODEM_MODE_LIB "LIBELLE_MODE_MODEM"
#define WIT_ADR_MODEM_ETAT_C "NUM_APPLICATION_MODEM"

#define WIT_ADR_MODEM_CMDE "COMMANDE_MODEM"				// commande modem
#define WIT_ADR_MODEM_TEL "TELEPHONE"				// commande Telephone modem
#define WIT_ADR_MODEM_NUM_APPLI "NUM_APPLICATION_MODEM"	// commande modem num appli
#define WIT_ADR_MODEM_VITESSE "MODE_ALLER_RETOUR"			// commande modem vitesse


#define WIT_ADR_LVAR	"LVAR"	// Liste des variables

#define WIT_ADR_PAR	"PAR"				// demande lecture EEPROM
#define WIT_ADR_PAR_REPONSE	"PAR="				// reponse 
#define WIT_ADR_DEBUT_PAR	"DEBUT_PAR"	// adresse de debut lecture
#define WIT_ADR_DONNEES_PAR "DONNEES_PAR" // Octet de donnees


#define WIT_ADR_PB "PB"
#define WIT_ADR_PB_REPONSE "PB="
#define WIT_ADR_PB_NUM "NUM_BOUCLE"
#define WIT_ADR_PB_VAR "VAR_COMMANDE_BOUCLE"

#define WIT_ADR_PB_LUNDI_DEB_H "DEB_BOUCLE_LUNDI_HR"
#define WIT_ADR_PB_LUNDI_DEB_M "DEB_BOUCLE_LUNDI_MN"
#define WIT_ADR_PB_LUNDI_FIN_H "FIN_BOUCLE_LUNDI_HR"
#define WIT_ADR_PB_LUNDI_FIN_M "FIN_BOUCLE_LUNDI_MN"
#define WIT_ADR_PB_MARDI_DEB_H "DEB_BOUCLE_MARDI_HR"
#define WIT_ADR_PB_MARDI_DEB_M "DEB_BOUCLE_MARDI_MN"
#define WIT_ADR_PB_MARDI_FIN_H "FIN_BOUCLE_MARDI_HR"
#define WIT_ADR_PB_MARDI_FIN_M "FIN_BOUCLE_MARDI_MN"
#define WIT_ADR_PB_MERCREDI_DEB_H "DEB_BOUCLE_MERCREDI_HR"
#define WIT_ADR_PB_MERCREDI_DEB_M "DEB_BOUCLE_MERCREDI_MN"
#define WIT_ADR_PB_MERCREDI_FIN_H "FIN_BOUCLE_MERCREDI_HR"
#define WIT_ADR_PB_MERCREDI_FIN_M "FIN_BOUCLE_MERCREDI_MN"
#define WIT_ADR_PB_JEUDI_DEB_H "DEB_BOUCLE_JEUDI_HR"
#define WIT_ADR_PB_JEUDI_DEB_M "DEB_BOUCLE_JEUDI_MN"
#define WIT_ADR_PB_JEUDI_FIN_H "FIN_BOUCLE_JEUDI_HR"
#define WIT_ADR_PB_JEUDI_FIN_M "FIN_BOUCLE_JEUDI_MN"
#define WIT_ADR_PB_VENDREDI_DEB_H "DEB_BOUCLE_VENDREDI_HR"
#define WIT_ADR_PB_VENDREDI_DEB_M "DEB_BOUCLE_VENDREDI_MN"
#define WIT_ADR_PB_VENDREDI_FIN_H "FIN_BOUCLE_VENDREDI_HR"
#define WIT_ADR_PB_VENDREDI_FIN_M "FIN_BOUCLE_VENDREDI_MN"
#define WIT_ADR_PB_SAMEDI_DEB_H "DEB_BOUCLE_SAMEDI_HR"
#define WIT_ADR_PB_SAMEDI_DEB_M "DEB_BOUCLE_SAMEDI_MN"
#define WIT_ADR_PB_SAMEDI_FIN_H "FIN_BOUCLE_SAMEDI_HR"
#define WIT_ADR_PB_SAMEDI_FIN_M "FIN_BOUCLE_SAMEDI_MN"
#define WIT_ADR_PB_DIMANCHE_DEB_H "DEB_BOUCLE_DIMANCHE_HR"
#define WIT_ADR_PB_DIMANCHE_DEB_M "DEB_BOUCLE_DIMANCHE_MN"
#define WIT_ADR_PB_DIMANCHE_FIN_H "FIN_BOUCLE_DIMANCHE_HR"
#define WIT_ADR_PB_DIMANCHE_FIN_M "FIN_BOUCLE_DIMANCHE_MN"
#define WIT_ADR_PB_EXCEPTION1_DEB_H "DEB_EXCEPTION1_HR"
#define WIT_ADR_PB_EXCEPTION1_DEB_M "DEB_EXCEPTION1_MN"
#define WIT_ADR_PB_EXCEPTION1_FIN_H "FIN_EXCEPTION1_HR"
#define WIT_ADR_PB_EXCEPTION1_FIN_M "FIN_EXCEPTION1_MN"
#define WIT_ADR_PB_EXCEPTION2_DEB_H "DEB_EXCEPTION2_HR"
#define WIT_ADR_PB_EXCEPTION2_DEB_M "DEB_EXCEPTION2_MN"
#define WIT_ADR_PB_EXCEPTION2_FIN_H "FIN_EXCEPTION2_HR"
#define WIT_ADR_PB_EXCEPTION2_FIN_M "FIN_EXCEPTION2_MN"

#define WIT_ADR_PE "PE"
#define WIT_ADR_PE_REPONSE "PE="
#define WIT_ADR_PE_NUM "NUM_EXCEPTION_PLANNING"
#define WIT_ADR_PE_DATE1_J "DEB_EXCEPTION_JOUR1"
#define WIT_ADR_PE_DATE1_M "DEB_EXCEPTION_MOIS1"
#define WIT_ADR_PE_JOUR1 "NB_JOURS_EXCEPTION1"
#define WIT_ADR_PE_DATE2_J "DEB_EXCEPTION_JOUR2"
#define WIT_ADR_PE_DATE2_M "DEB_EXCEPTION_MOIS2"
#define WIT_ADR_PE_JOUR2 "NB_JOURS_EXCEPTION2"
#define WIT_ADR_PE_DATE3_J "DEB_EXCEPTION_JOUR3"
#define WIT_ADR_PE_DATE3_M "DEB_EXCEPTION_MOIS3"
#define WIT_ADR_PE_JOUR3 "NB_JOURS_EXCEPTION3"
#define WIT_ADR_PE_DATE4_J "DEB_EXCEPTION_JOUR4"
#define WIT_ADR_PE_DATE4_M "DEB_EXCEPTION_MOIS4"
#define WIT_ADR_PE_JOUR4 "NB_JOURS_EXCEPTION4"
#define WIT_ADR_PE_DATE5_J "DEB_EXCEPTION_JOUR5"
#define WIT_ADR_PE_DATE5_M "DEB_EXCEPTION_MOIS5"
#define WIT_ADR_PE_JOUR5 "NB_JOURS_EXCEPTION5"
#define WIT_ADR_PE_DATE6_J "DEB_EXCEPTION_JOUR6"
#define WIT_ADR_PE_DATE6_M "DEB_EXCEPTION_MOIS6"
#define WIT_ADR_PE_JOUR6 "NB_JOURS_EXCEPTION6"
#define WIT_ADR_PE_DATE7_J "DEB_EXCEPTION_JOUR7"
#define WIT_ADR_PE_DATE7_M "DEB_EXCEPTION_MOIS7"
#define WIT_ADR_PE_JOUR7 "NB_JOURS_EXCEPTION7"
#define WIT_ADR_PE_DATE8_J "DEB_EXCEPTION_JOUR8"
#define WIT_ADR_PE_DATE8_M "DEB_EXCEPTION_MOIS8"
#define WIT_ADR_PE_JOUR8 "NB_JOURS_EXCEPTION8"
#define WIT_ADR_PE_DATE9_J "DEB_EXCEPTION_JOUR9"
#define WIT_ADR_PE_DATE9_M "DEB_EXCEPTION_MOIS9"
#define WIT_ADR_PE_JOUR9 "NB_JOURS_EXCEPTION9"
#define WIT_ADR_PE_DATE10_J "DEB_EXCEPTION_JOUR10"
#define WIT_ADR_PE_DATE10_M "DEB_EXCEPTION_MOIS10"
#define WIT_ADR_PE_JOUR10 "NB_JOURS_EXCEPTION10"
#define WIT_ADR_PE_DATE11_J "DEB_EXCEPTION_JOUR11"
#define WIT_ADR_PE_DATE11_M "DEB_EXCEPTION_MOIS11"
#define WIT_ADR_PE_JOUR11 "NB_JOURS_EXCEPTION11"
#define WIT_ADR_PE_DATE12_J "DEB_EXCEPTION_JOUR12"
#define WIT_ADR_PE_DATE12_M "DEB_EXCEPTION_MOIS12"
#define WIT_ADR_PE_JOUR12 "NB_JOURS_EXCEPTION12"
#define WIT_ADR_PE_DATE13_J "DEB_EXCEPTION_JOUR13"
#define WIT_ADR_PE_DATE13_M "DEB_EXCEPTION_MOIS13"
#define WIT_ADR_PE_JOUR13 "NB_JOURS_EXCEPTION13"
#define WIT_ADR_PE_DATE14_J "DEB_EXCEPTION_JOUR14"
#define WIT_ADR_PE_DATE14_M "DEB_EXCEPTION_MOIS14"
#define WIT_ADR_PE_JOUR14 "NB_JOURS_EXCEPTION14"
#define WIT_ADR_PE_DATE15_J "DEB_EXCEPTION_JOUR15"
#define WIT_ADR_PE_DATE15_M "DEB_EXCEPTION_MOIS15"
#define WIT_ADR_PE_JOUR15 "NB_JOURS_EXCEPTION15"
#define WIT_ADR_PE_DATE16_J "DEB_EXCEPTION_JOUR16"
#define WIT_ADR_PE_DATE16_M "DEB_EXCEPTION_MOIS16"
#define WIT_ADR_PE_JOUR16 "NB_JOURS_EXCEPTION16"
#define WIT_ADR_PE_DATE17_J "DEB_EXCEPTION_JOUR17"
#define WIT_ADR_PE_DATE17_M "DEB_EXCEPTION_MOIS17"
#define WIT_ADR_PE_JOUR17 "NB_JOURS_EXCEPTION17"
#define WIT_ADR_PE_DATE18_J "DEB_EXCEPTION_JOUR18"
#define WIT_ADR_PE_DATE18_M "DEB_EXCEPTION_MOIS18"
#define WIT_ADR_PE_JOUR18 "NB_JOURS_EXCEPTION18"
#define WIT_ADR_PE_DATE19_J "DEB_EXCEPTION_JOUR19"
#define WIT_ADR_PE_DATE19_M "DEB_EXCEPTION_MOIS19"
#define WIT_ADR_PE_JOUR19 "NB_JOURS_EXCEPTION19"
#define WIT_ADR_PE_DATE20_J "DEB_EXCEPTION_JOUR20"
#define WIT_ADR_PE_DATE20_M "DEB_EXCEPTION_MOIS20"
#define WIT_ADR_PE_JOUR20 "NB_JOURS_EXCEPTION20"
#define WIT_ADR_PE_DATE_J "DEB_EXCEPTION_JOUR"
#define WIT_ADR_PE_DATE_M "DEB_EXCEPTION_MOIS"
#define WIT_ADR_PE_JOUR "NB_JOURS_EXCEPTION"


#define WIT_ADR_REF	"REF"				// demande reference logicielle
#define WIT_ADR_REF_REPONSE	"REF="			// rep reference logicielle
#define WIT_ADR_REF_VERSION	"VERSION_REF"			// version reference logicielle
#define WIT_ADR_REF_TYPE "TYPE_EQT"

#define WIT_ADR_REF_TYPE_FORCEX	"FX"
#define WIT_ADR_REF_TYPE_FORCEXmin	"Fx"
#define WIT_ADR_REF_TYPE_FORCEPLUS	"FP"
#define WIT_ADR_REF_TYP_FORCEPLUSmin "Fp"
#define WIT_ADR_REF_TYPE_CLIP	"Cc"
#define WIT_ADR_REF_TYPE_CLIPNANO	"Cn"


#define WIT_ADR_RESS	"RESS"				// demande param d'une ressource
#define WIT_ADR_RESS_REPONSE	"RESS="			// rep ressource
#define WIT_ADR_NUM_RESS	"NUM_RESS"		// numero de la ressource
#define WIT_ADR_FCT_RESS	"FONCTION_LOGICIELLE"		// fonction de la ressource	
#define WIT_ADR_ZONE_RESS	"ZONE_RESSOURCE"		// zone 	
#define WIT_ADR_CLASSE_RESS	"CLASSE_RESSOURCE"	// classe
#define WIT_ADR_LIB_RESS	"LIBELLE_RESSOURCE"		// lib

#define WIT_ADR_RESSN	"RESSN"				// demande param de N ressource

#define WIT_ADR_TEL	"TEL"					// demande lecture TEL
#define WIT_ADR_TEL_REPONSE	"TEL="			// reponse TEL
#define WIT_ADR_NUM_DIRECTION_TEL	"NUM_DIRECTION_TEL"		// numero de direction (1à5)
#define WIT_ADR_NUM_TEL	"NUM_TELEPHONE"			// num tel
#define WIT_ADR_TEMPO_TEL	"TEMPORISATION"			// temporisation entre tentative
#define WIT_ADR_NB_REPETITION_TEL	"NB_REPETITION"			// nombre de repet
#define WIT_ADR_MODEM_TYPE_MODULATION	"TYPE_MODULATION"			// Type de modulation (0=V23;1=V22Bis;2=V22;3=V21)
#define WIT_ADR_APPLI_TEL	"NUM_APPLICATION_TEL"			// numero d'application (0=Auto;1=Videotex;4=Imprimante;6=TRSII;15=Pageur;16=GTA)
#define WIT_ADR_PAGER_TEL	"TYPE_PAGER"			// 
#define WIT_ADR_PWD_TEL	"PASSWORD_PAGER"				// mot de passe
#define WIT_ADR_CODE0_TEL	"CODE0_PAGER"			// 
#define WIT_ADR_CODE1_TEL	"CODE1_PAGER"			// 
#define WIT_ADR_CODE2_TEL	"CODE2_PAGER"			// 
#define WIT_ADR_CODE3_TEL	"CODE3_PAGER"			// 
#define WIT_ADR_CODE4_TEL	"CODE4_PAGER"			// 
#define WIT_ADR_CODE5_TEL	"CODE5_PAGER"			// 
#define WIT_ADR_CODE6_TEL	"CODE6_PAGER"			// 
#define WIT_ADR_CODE7_TEL	"CODE7_PAGER"			// 
#define WIT_ADR_MODE0_TEL	"MODE0_PAGER"			// 
#define WIT_ADR_MODE1_TEL	"MODE1_PAGER"			// 
#define WIT_ADR_MODE2_TEL	"MODE2_PAGER"			// 
#define WIT_ADR_MODE3_TEL	"MODE3_PAGER"			// 
#define WIT_ADR_MODE4_TEL	"MODE4_PAGER"			// 
#define WIT_ADR_MODE5_TEL	"MODE5_PAGER"			// 
#define WIT_ADR_MODE6_TEL	"MODE6_PAGER"			// 
#define WIT_ADR_MODE7_TEL	"MODE7_PAGER"			// 

#define WIT_ADR_VAR	"VAR"					// demande lecture variable
#define WIT_ADR_VAR_REPONSE	"VAR="			// rep variable

#define	WIT_ADR_TIME "TIME"


#define WIT_ADR_TRACE	"TRACE"				// commande le fct d'une trace
//#define WIT_ADR_NUM_TRACE	"NUM_TRACE"		// numero de la trace
#define WIT_ADR_TRACE_ETAT	"ETAT_TRACE"	// Etat de la trace
#define WIT_NB_SEP_ENTETE_TRACE 9			// un de moins que T
#define WIT_ADR_TRACE_VALEUR "VALEUR_TRACE"
#define WIT_ADR_TRACE_RAZ_DATE "RAZ_TRACE"
#define WIT_FILE_SAVE_DATE_TRACE "DevIOIETRSIIHistoTrace"
#define WIT_ADR_TRACE_NB_VALEURS "NB_VALEURS"
#define WIT_FILE_SAVE_DATE_TRACE_ULTIME "DevIOIETRSIIHistoTraceulTime"

#define WIT_ADR_T "T"
#define WIT_ADR_T_REPONSE "T="
#define WIT_ADR_T_NB_VALEURS "NB_VALEURS"
#define WIT_ADR_T_ETAT "ETAT_T"
//#define WIT_ADR_NUM_T "NUM_T"
#define WIT_NB_SEP_ENTETE_T 10
#define WIT_ADR_T_VALEUR "VALEUR_T"
#define WIT_ADR_AL_VALEUR_MIN_T "ALRM_MIN_VALEUR_T"
#define WIT_ADR_AL_VALEUR_MAX_T "ALRM_MAX_VALEUR_T"

#define WIT_ADR_T_RAZ_DATE "RAZ_T"
#define WIT_FILE_SAVE_DATE_T "DevIOIETRSIIHistoT"
#define WIT_FILE_SAVE_DATE_T_ULTIME "DevIOIETRSIItHistoTulTime"
#define WIT_ADR_HISTOT_DOWNLOAD	"INCOMPLET_T"
// nombre de d'échantillons max pour T
#define WIT_MAX_HISTO_RECORD 200


#define WIT_ADR_TP "TP"
#define WIT_ADR_TP_REPONSE "TP="
#define WIT_ADR_TP_ETAT "ETAT_TP"
#define WIT_ADR_TP_NAME "NOM_TP"
#define WIT_ADR_TP_NBPAS "NB_TP"
#define WIT_ADR_TP_UNIT "UNITE_TP"
#define WIT_ADR_TP_MOYENNE "MOY_TP"
#define WIT_ADR_TP_MINI "MINI_TP"
#define WIT_ADR_TP_MAX "MAX_TP"
#define WIT_ADR_TP_TYPE "TYPE_TP"
#define WIT_ADR_TP_LIB "LIB_TP"



#define WIT_ADR_J "J"
#define WIT_ADR_J_REPONSE "J="
#define WIT_ADR_INDEX_J "INDEX"
#define WIT_ADR_NBEVT_J "NBEVTS"
#define WIT_ADR_GROUPE_J "GROUPE_EVT"
#define WIT_ADR_IDSITE_J "SITE_ID"
#define WIT_ADR_NOMSITE_J "SITE_NOM"
#define WIT_ADR_NUMRESS_J "NUM_RESS_J"
#define WIT_ADR_LIBRESS_J "LIBELLE_RESS"
#define WIT_ADR_STATUT_J "STATUT_CODE"
#define WIT_ADR_VALEUR_J "VALEUR"
#define WIT_ADR_AL_VALEUR_MIN_J "ALRM_MIN_VALEUR_J"
#define WIT_ADR_AL_VALEUR_MAX_J "ALRM_MAX_VALEUR_J"

#define WIT_ADR_ATTRIBUT_J "ATTRIBUT"
#define WIT_ADR_VALEUR_ATTRIBUT_J "VALEUR_ATTRIBUT"
#define WIT_ADR_INFO_J "INFO"
#define WIT_ADR_REQCOMPLETE_J "COMPLETE"
#define WIT_ADR_J_RAZ_DATE "RAZ_J"
#define WIT_FILE_SAVE_DATE_J	"WITHistoJ"
#define WIT_FILE_SAVE_DATE_J_INDEX	"WITHistoJIndex"
#define WIT_ADR_HISTOJ_DOWNLOAD	"INCOMPLET_J"
#define WIT_ADR_J_ACQUIT "ACQUIT_ALARM"
#define WIT_FILE_SAVE_DATE_J_INDEX_ACQUIT	"WITHistoJIndexAcquit"

#define WIT_ADR_EVEN "EVEN"
#define WIT_ADR_EVEN_ALL_DIR "X"
#define WIT_ADR_EVEN_REPONSE "EVEN="
#define WIT_ADR_EVEN_REPONSE_DATE 2
#define WIT_ADR_EVEN_REPONSE_RES 3
#define WIT_ADR_EVEN_REPONSE_CODE 4
#define WIT_ADR_EVEN_REPONSE_VAR 5

#define	WIT_ADR_PLANNING "PLANNING"

#define WIT_ADR_eRESS "eRESS"
#define WIT_ADR_eRESS_REPONSE "eRESS="
#define WIT_ADR_eRESS_NUM_RESS	"NUM_RESS"		// numero de la ressource
#define WIT_ADR_eRESS_LABEL_RESS	"LABEL_RESSOURCE"	// Label
#define WIT_ADR_eRESS_INDEX	"LABEL_INDEX"	// Index
#define WIT_ADR_eRESS_INDEX_P	"Index.P"	// Index.P
/*#define WIT_ADR_eRESS_P0	"LABEL_P0"	// Index.P0
#define WIT_ADR_eRESS_P1	"LABEL_P1"	// Index.P1
#define WIT_ADR_eRESS_P2	"LABEL_P2"	// Index.P2
#define WIT_ADR_eRESS_P3	"LABEL_P3"	// Index.P3
#define WIT_ADR_eRESS_P4	"LABEL_P4"	// Index.P4
#define WIT_ADR_eRESS_P5	"LABEL_P5"	// Index.P5
#define WIT_ADR_eRESS_P6	"LABEL_P6"	// Index.P6
#define WIT_ADR_eRESS_P7	"LABEL_P7"	// Index.P7
#define WIT_ADR_eRESS_P8	"LABEL_P8"	// Index.P8
#define WIT_ADR_eRESS_P9	"LABEL_P9"	// Index.P9
#define WIT_ADR_eRESS_P10	"LABEL_P10"	// Index.P10
#define WIT_ADR_eRESS_P11	"LABEL_P11"	// Index.P11
#define WIT_ADR_eRESS_P12	"LABEL_P12"	// Index.P12
#define WIT_ADR_eRESS_P13	"LABEL_P13"	// Index.P13
#define WIT_ADR_eRESS_P14	"LABEL_P14"	// Index.P14
*/
#define WIT_ADR_eRESS_P		"LABEL_P"
#define WIT_ADR_eRESS_VAL	"VALUE_P"	// valeur associée à Index.Pxx
#define WIT_ADR_eRESS_DAY	"DAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_MONDAY	"MONDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_TUESDAY	"TUESDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_WEDNESDAY	"WEDNESDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_THURSDAY	"THURSDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_FRIDAY	"FRIDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_SATURDAY	"SATURDAY"	// 96 quart heure associés à Index.Day
#define WIT_ADR_eRESS_SUNDAY	"SUNDAY"	// 96 quart heure associés à Index.Day

#define WIT_ADR_eRESSL "eRESSL"
#define WIT_ADR_eRESSL_REPONSE "eRESSL="
//#define WIT_ADR_eRESSL_NUM_RESS	"NUM_RESS"		// numero de la ressource
#define WIT_ADR_eRESSL_CLASSE_RESS	"CLASSE_RESSOURCE"	// classe
#define WIT_ADR_eRESSL_LISTE_RESS	"LISTE_RESSOURCE"	// liste des ressources
#define WIT_ADR_eRESSL_NB_RESS	"NB_RESSOURCE"	// Nombre des ressources
#define WIT_ADR_eRESSLALL "eRESSLA"

#define	WIT_ADR_FILE "PLANNING"

//////////////
#define WIT_STATUT	"STATUT"				// statut

#define WIT_REQUETE_SANS_IDENTITE			"-NOADR"		//la requête n'est pas précédée de l'identité de l'équipement
#define WIT_ARG_ACQUIT_AUTO					"-ACQALARM"		//acquittement automatique des alarmes
#define WIT_ARG_MAJ_HEURE					"-UPDTIME"		//Mise à l'heure automatique des équipements
#define WIT_ARG_AD_999_TRACE				"-999T"			//autodécouverte avec 999 trace
//////////////

// Const Libelle pour req MODEM
// @@ BG voir pour multilangue
#define LIB_VEILLE "Veille"
#define LIB_ACHEMINEMENT "Acheminement"
#define LIB_REPONSE	"Réponse"
#define LIB_COMMUNICATION	"Communication"

#define LIB_ATTENTE	"Attente (Modem en veille)"
#define LIB_DEF_CNX	"Defaut de connexion"
#define LIB_PAS_CORRESPONDANT	"Pas de correspondant"
#define LIB_TPS_MAX_ACHEMINEMENT	"Temps maxi d'acheminement depasse"
#define LIB_DEF_RETOUR	"Defaut de retournement en retour"
#define LIB_DEF_ALLER	"Defaut de retournement en aller"
#define LIB_DIR_HS	"Direction hors service"
#define LIB_DEMANDE_RACCROCHE	"Demande de raccrocher apres numerotation"
#define LIB_APPEL_ERRONE	"Appel errone"
#define LIB_DEF_APPEL_V21	"Defaut appel en V21"
#define LIB_DEF_APPEL_V22	"Defaut appel en V22"
#define LIB_ERR_REP_V22	"Erreur durant la réponse en V22"
#define LIB_RACCROCHE_NUM	"Raccroche apres numerotation"
#define LIB_DEF_TONALITE	"Defaut tonalite"
#define LIB_OCCUPE	"Occupe"
#define LIB_PERTE_PORTEUSE	"Perte porteuse"
#define LIB_ALLER "1200 Bauds à l'emission, 75 en reception"
#define LIB_RETOUR "1200 Bauds en reception, 75 en emission"

#define LIB_00_EXT	"Espace ID Libre"
#define LIB_01_EXT	"Liaison correcte"
#define LIB_02_EXT	"Probleme durant le transfert de parametre"
#define LIB_03_EXT	"Probleme ecriture de l'EEPROM"
#define LIB_04_EXT	"Erreur longueur de trame"
#define LIB_05_EXT	"Erreur de code commande"
#define LIB_06_EXT	"Extension en attente"
#define LIB_07_EXT	"Extension disparue !"
#define LIB_08_EXT	"Depassement acces table IO"
#define LIB_09_EXT	"Erreur de checksum"
#define LIB_10_EXT	"Erreur de la trame"
#define LIB_11_EXT	"Absence de statut en ecriture"
#define LIB_12_EXT	"Mise en mode localisation"
#define LIB_13_EXT	"Arret du mode localisation"
#define LIB_14_EXT	"Extension differente !"
#define LIB_15_EXT	"Extension inconnue !"

#define LIB_MONET2	"MONET 2"
#define LIB_BIMONET	"BIMONET"
#define LIB_FORCE100	"FORCE 100"
#define LIB_FORCEX	"FORCE X (0 à 16)"
#define LIB_FORCEBIMODEM	"FORCE Bi-Modem"
#define LIB_FORCEMINI	"FORCE MINI"
#define LIB_FORCEPLUS	"FORCE PLUS"
#define LIB_FORCEECO	"FORCE ECO"
#define LIB_CLIP	"CLIP"
#define LIB_CLIPNANO	"CLIP NANO"
#define LIB_MODEMRTC	"MODEM RTC"
#define LIB_MODEMBUS	"MODEM BUS LS"
#define LIB_MODEMRADIO	"MODEM RADIO"
#define LIB_MODEMLS	"MODEM LS"
#define LIB_DEFAUT	"APPAREIL STANDARD"


#define MAX_LEN_TYPE_APP 20
#define MAX_QUART_HEURE 96

// intervale de temps d'envoi OPC en ms
#define WIT_DEF_INTER_SEND_OPC 200

#define LEN_MAX_LINE_MINITEL	4096	// pour redirection des US vers les minitel ou autre

#define CHAINE_VIDE ""

#define CHAMPS_CODE	"-CODE"
#define CHAMPS_USER	"-USER"
#define CHAMPS_PWD  "-PWD"

// caract de req
#define CAR_TAB		0x09
#define CAR_SPACE	0x20
#define CAR_ETX		0x03
#define CAR_CR		0x0D
#define CAR_CRLF	0x0A
#define CAR_GUILLEMET	0x22
#define CAR_SLASH	0x2F
#define CAR_POINT	0x2E
#define CAR_VIRGULE	','
#define CAR_ESPACE	0x20
#define CAR_CROCHET_OUVERT	0x5B
#define CAR_CROCHET_FERME	0x5D
#define CAR_PIPE	0x7C

#define CAR_READ	'?'
#define CAR_WRITE	'!'
#define CAR_EGAL	'='

#define CAR_T		'T'
#define CAR_J		'J'
#define CAR_E		'E'
// M : marche, A : Arret , C : Clear
#define CAR_MARCHE		'M'				// pour la commande de fct d'une trace
#define CAR_ARRET		'A'
#define CAR_CLEAR		'C'	

#define ETAT_TRACE_MARCHE		1				// pour la commande de fct d'une trace
#define ETAT_TRACE_ARRET		0
#define ETAT_TRACE_CLEAR		2	

#define CH_PIPE	"|"

#define CH_INTTEROG "?"

#define CAR_INDEX '#'

#define CAR_D 'D'
#define CAR_ETOILE '*'

#define CAR_ZERO '0'
#define CAR_UN '1'

#define CAR_FORCE		'F'
#define CAR_CLIP		'C'	

#define LEN_INDEX_J 20
#define LEN_DATE_J 20
#define LEN_SITEID_J 5
#define LEN_NOMSITE_J 256
#define LEN_POINTID_J 5
#define LEN_NOMPOINT_J 256
#define LEN_STATUT_J 2
#define LEN_VALEUR_J 256
#define LEN_ATTRIBUT_J 256
#define LEN_INFO_J 256

#define MAX_DATE_CHAINE 19

 // #define MAX_RESSOURCE 255
#define MAX_RESSOURCE 999

#define MAX_EXCEPTION_CLIP 20
#define MAX_RESSOURCE_EASY	9999
#define	MAX_INDEX_EASY			15
// pour autodécouverte
#define WIT_DEVIO_BLOC_SINGLE "-SINGLEWRITE"  //AFAIRE devrait déjà etre defini 

#define LEN_VERSION 20
#define LEN_LIBELLE 256
#define LEN_NAME_VAR 40
#define DISCO_NAME_BOOL_BLOCJ	"DEF" // pour DEFAULT
#define DISCO_NAME_FLOAT_BLOCJ	"MES" // pour mesure
#define DISCO_NAME_LONG_BLOCJ	"CPT" // pour compteur
#define DISCO_NAME_BOOL_BLOCT	"TRACE" // pour trace TOR
#define DISCO_NAME_FLOAT_BLOCT	"TRACE" // pour trace ANA
#define	DISCO_PREFIXE_VARIABLE_RESSOURCE_BOOL "Br"
#define	DISCO_PREFIXE_VARIABLE_RESSOURCE_FLOAT "Fr"
#define	DISCO_PREFIXE_VARIABLE_RESSOURCE_MOT "Wr"
#define	DISCO_PREFIXE_VARIABLE_RESSOURCE_LONG "Lr"
#define DISCO_PREFIXE_VARIABLE_RESSOURCE_DEFAUT		9999 // Si on ne retrouve pas un n° ressource

// Définition des types de requetes WIT
//
typedef enum e_WIT_REQUEST_TYPE
{
	WIT_REQ_INCONNU,
	WIT_REQ_NOT_SUPPORTED,
	WIT_REQ_R_ACCES,
	WIT_REQ_R_ACTIF,
	WIT_REQ_R_APPLIC,
	WIT_REQ_R_D,	//5
	WIT_REQ_R_DATE, 
	WIT_REQ_R_E,
	WIT_REQ_R_ETAT,
	WIT_REQ_R_EVAL,
	WIT_REQ_R_EXT,	//10
	WIT_REQ_R_I,	
	WIT_REQ_R_IDENT,
	WIT_REQ_R_J,
	WIT_REQ_R_LVAR,
	WIT_REQ_R_MEMOIRE,	//15
	WIT_REQ_R_MODEM,	
	WIT_REQ_R_PAR,
	WIT_REQ_R_PB,
	WIT_REQ_R_PE,
	WIT_REQ_R_RESS,	//20
	WIT_REQ_R_T,		
	WIT_REQ_R_TEL,
	WIT_REQ_R_TIME,
	WIT_REQ_R_TRACED,
	WIT_REQ_R_VAR,		//25
	WIT_REQ_R_REF,	
	WIT_REQ_R_TP,	
	WIT_REQ_R_RESSN,
	WIT_REQ_R_ETATN,
	WIT_REQ_R_eRESSL,	//30
	WIT_REQ_R_eRESSLALL,	//30
	WIT_REQ_R_eRESS,
	WIT_REQ_W_ACTIF,	
	WIT_REQ_W_APPLIC,
	WIT_REQ_W_D,
	WIT_REQ_W_DATE,
	WIT_REQ_W_ETAT,
	WIT_REQ_W_IDENT,
	WIT_REQ_W_MODEM,
	WIT_REQ_W_MEMOIRE,
	WIT_REQ_W_PAR,
	WIT_REQ_W_PB,
	WIT_REQ_W_PE,
	WIT_REQ_W_TEL,
	WIT_REQ_W_TIME,
	WIT_REQ_W_TRACE,
	WIT_REQ_W_VAR,
	WIT_REQ_W_ETATN,
	WIT_REQ_W_TP,	
	WIT_REQ_W_eRESS,
	WIT_REQ_F_READ,
	WIT_REQ_F_WRITE,
	WIT_REQ_D_READ,
	WIT_REQ_D_WRITE,
	WIT_REQ_H_J,
	WIT_REQ_H_T,
	WIT_REQ_H_TRACE,
	WIT_REQ_H_EVEN

} E_WIT_REQUEST_TYPE;

// Définition des types d'infos utiles aux histo
//
typedef enum e_WIT_HISTO_TYPE_CONTEXT
{
	WIT_HISTO_INFO_INCONNU,
	WIT_HISTO_INFO_SUPPORTED,
	WIT_HISTO_INFO_DATEJ,
	WIT_HISTO_INFO_INDEXJ,
	WIT_HISTO_INFO_INDEXJACQUIT,
	WIT_HISTO_INFO_DATET,
	WIT_HISTO_INFO_DATET_ULTIME,
	WIT_HISTO_INFO_DATETRACE,	
	WIT_HISTO_INFO_DATETRACE_ULTIME

} E_WIT_HISTO_TYPE_CONTEXT;

//CANAL
// pour proteger question reponse avec plusieur equipement
enum _EvtChannel
	{	
		EVT_SEND,			// On a quelque chose à envoyer
		EVT_RECEIVE,			// On a reçue quelque CHOSE
		EVT_RECEIVE_TRAME_ERROR, // On a reçue quelque CHOSE 
		EVT_TIME_OUT_RECEIVE,   // on a pas encore eu de reponse
		EVT_TRANSITION,		//transition for READY
		EVT_FRAME_UNEXPECTED, //trame inattendue
		MAX_EVTS_CHANNEL
	};
enum _EtatsChannel
	{
		ATT_CHANNEL_READY,
		ATT_CHANNEL_BUSY,
		ATT_CHANNEL_PRESQUE_READY,
		MAX_ETATS_CHANNEL
	};
	

//EQUIPEMENT
// liste d'evts automate
enum _Evt
	{							// événement de l'automate en lecture.
	// Eq Receiver
	EVT_CMD_CNX,				// demande l'identification du WIT
	EVT_CMD_REQUEST,			// demande (tous sauf relative à la demande de connection du serveur)
	EVT_REPONSE,				// réponse OK	
	EVT_CNX_NOT_OK,				// réponse non OK
	EVT_TRAME_ERROR,			// erreur trame	
	EVT_TIMEOUT,				// timeout
	EVT_MAX_RETRY,              // max tentative					
	EVT_CMD_DCNX,					// disconnexion logique
	EVT_DIS_START,		
	EVT_DIS_RESS,		
	EVT_DIS_ETAT,		
	EVT_DIS_TRACE,		
	EVT_DIS_END,		
	EVT_DIS_NOT_OK,
	EVT_FILE_START,
	EVT_FILE_PE,
	EVT_FILE_PB,
	EVT_FILE_END,
	EVT_FILE_NOT_OK,
	EVT_FIRST_HISTO,
	EVT_NEXT_HISTO,
	EVT_ENCODE_ERROR,
	EVT_SEND_ACK_HISTO,
	EVT_QUERY_TYPE_T,
	MAX_EVTS					// maximum d'événements en lecture
	};

// liste d'etat automate
enum _Etats
	{						// états de l'automate en lecture
	ATT_NEUTRE,				// non connecté
	ATT_REP_IDENT,			// attente de l'identifiant
	ATT_REP_ACCES,			// connection logique avec niveau d'accés 
	ATT_REP_DATE,			// attente de la mise à l'heure 
	ATT_CONNECTE,			//	connecté.	
	ATT_REP_REQUEST,		//	attente acquittement commande (READ,WRITE,HISTO,etc...).
	ATT_REP_DIS_REF,
	ATT_REP_DIS_RESS,
	ATT_REP_DIS_ETAT,
	ATT_REP_DIS_TRACE,
	ATT_REP_FILE_PE,
	ATT_REP_FILE_PB,
	ATT_FIN_HISTO,
	ATT_ACK_HISTO,
	ATT_REP_TYPE_T,
	MAX_ETATS
	};


// Type d'équipement

enum e_WitTypeEqt{
	UNKNOWN,
	FORCE,
	FORCEP,			
	FORCEX,
	FORCEI,
	CLIPN,
	CLIP,
	EASY,
	WIT_TYPEEQT_MAX
};


typedef struct s_EltChannelSend			
{
	USHORT				usLenLPDUSend; // taille du PDU associé au DATA émise
	UCHAR				abyLPDUSend[LEN_BUFFER_LPDU+1]; // PDU à emettre
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1]; 
	ULONG  ulTimeOut;						   //timeout de l'équipement
	BOOL   bIncoming;
	BOOL   bUnsollIdent;
	// Call adress if RTC, ISDN... in use
    UCHAR				aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; 

} ELT_CHANNEL_SEND,*PELT_CHANNEL_SEND;

typedef struct s_EltSrvRequest			
{
	PVOID  pvRequest;		// demande issue du serveur	
	USHORT usRid;
	ULONG ulLength;
	USHORT usPriority;
	
} DEVIO_SRV_REQUEST_BIG,*P_DEVIO_SRV_REQUEST_BIG;


//Structure de Reponse Trame OK,ERROR,Timeout etc pour n'avoir qu'un seul THREAD qui gère les CTX Equipement 

#define DEVIO_RID_WIT_REPONSE		DEVIO_RID_USER+2
#define DEVIO_RID_WIT_TRAME_ERROR	DEVIO_RID_USER+3
#define DEVIO_RID_WIT_TIMEOUT		DEVIO_RID_USER+4

typedef struct _sDevIoWitResponseChannel{
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	PSZ					pszLPDUReceive;
	USHORT				usLenLPDUReceive; // PDU associé au DATA reçue
}DEVIO_WIT_RESPONSE,*PDEVIO_WIT_RESPONSE;


// structure d'informations globales de méorisation de contexte
typedef struct _sDevIoWit{
	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE hIEHandle;					// handle de l'IE dans la conf
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//
	//
	ULONG	ulDefaultTimeOut;				// issu de la conf		TIME OUT
	USHORT	usDefaultMaxRetry;				// issu de la conf		MAX RETRY
	// 
	BOOL					bScreen;		// trace écran demandées
	BOOL					bLog;			// trace écrans dans fichier
	// Paramètre de simulation
	BOOL					bAutoEvolution;	// incrémentation des ANA, FLIP/FLOP BOOL
	BOOL	bChecksum;	//utilisation de cheksum
	BYTE    byEndCar;	//caracère de fin	
	BYTE	bySeparator;

	UCHAR   aucAckJ[DEVIO_NAME_LAYER+1];


}DEVIO_WIT_GLOBAL_INFOS,PDEVIO_WIT_GLOBAL_INFOS;

// structure de sauvegarde des Libellés des ressources pour l'auto-decouverte 
typedef struct s_DiscoveryRecordRess {
	USHORT	usNumRess;				// N° ressource
	USHORT	usType;		// Type TOR ou ANA
	UCHAR	aucDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1]; // libellé 
}_DISCOVERY_RECORD_RESS,*PDISCOVERY_RECORD_RESS;

typedef struct s_DiscoveryRecordRessRequest  _DISCOVERY_RECORD_RESS_REQUEST,*PDISCOVERY_RECORD_RESS_REQUEST ;

struct s_DiscoveryRecordRessRequest{
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	_DISCOVERY_RECORD_RESS	sDiscoveryRecordRess[1];
};
// structure de sauvegarde des traces pour l'auto-decouverte 

typedef struct s_DiscoveryRecordTrace {
//	USHORT	usNumTrace;				// N° trace
	UCHAR	aucName[DEVIO_LEN_OBJECT_NAME+1]; // Nom de la variable 
	USHORT	usType;		// Type TOR ou ANA
	INT		iNumRess;		// N° de ressource associée
	UCHAR	aucDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1]; // libellé 
}_DISCOVERY_RECORD_TRACE,*PDISCOVERY_RECORD_TRACE;


// structure de sauvegarde des exceptions des plannings horaires 
typedef struct s_ExceptionRecord {
	USHORT	usNumException;				// N° Exception 1 à 20
	USHORT	usStartDateJour;		// Jour de début de la Date d'Exception
	USHORT	usStartDateMois;		// Mois de début de la Date d'Exception
//	USHORT	usNbJour;		// Nombre de jours de l'exception
	USHORT	usStopDateJour;		// Jour de début de la Date d'Exception
	USHORT	usStopDateMois;		// Mois de début de la Date d'Exception
}_EXCEPTION_RECORD_PLANNING,*PEXCEPTION_RECORD_PLANNING;

typedef struct s_ExceptionRecordRequest  _EXCEPTION_RECORD_REQUEST,*PEXCEPTION_RECORD_REQUEST ;

struct s_ExceptionRecordRequest{
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	_EXCEPTION_RECORD_PLANNING	sExceptionRecord[1];
};

// structure de sauvegarde des N° de ressources pour les planning horaires EASY 
typedef struct s_ProgHorRess {
	USHORT	usNumRess;				// N° ressource
	USHORT	usClasse;		// prog quotidien = 340 , prog hebdo=341
}_PROG_HORAIRE_RESS,*PPROG_HORAIRE_RESS;

typedef struct s_ProgramHoraireRecordRess  _PROG_HORAIRE_RECORD_RESS,*PPROG_HORAIRE_RECORD_RESS ;

struct s_ProgramHoraireRecordRess {
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	_PROG_HORAIRE_RESS	sRessourcePH[1];
};

// structure de sauvegarde des time period pour le EASY
typedef struct s_WitTimePeriod WIT_TIME_PERIOD, *PWIT_TIME_PERIOD;
struct s_WitTimePeriod {
	USHORT							usStartHour;
	USHORT							usStartMinute;
	USHORT							usStopHour;
	USHORT							usStopMinute;
	USHORT							usIndexP;
};

typedef struct s_WitTimePeriodRecord  WIT_TIME_PERIOD_RECORD,*PWIT_TIME_PERIOD_RECORD ;

struct s_WitTimePeriodRecord{
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	WIT_TIME_PERIOD	sWitTimePeriod[1];
};

// structure de sauvegarde des libellés des periodes pour le EASY
typedef struct s_WitIndexPeriod WIT_INDEX_PERIOD, *PWIT_INDEX_PERIOD;
struct s_WitIndexPeriod {
	UCHAR							aucIndexP[4];
	UCHAR							aucLabel[LEN_LIBELLE+1];
	UCHAR							aucValue[LEN_NAME_VAR];
	USHORT							usIndexP;
};

typedef struct s_WitIndexPeriodRecord  WIT_INDEX_PERIOD_RECORD,*PWIT_INDEX_PERIOD_RECORD ;

struct s_WitIndexPeriodRecord{
	USHORT		usMaxElements;			
	USHORT		usNumberOfElements;
	WIT_INDEX_PERIOD	sWitIndexPeriod[1];
};


/*-- Structure CONTEXTE PAR EQUIPEMENTS ----------------*/
typedef struct _sCtxEquipmentWIT{
	
	BOOL   bLog;         //False
	//_DEVIO_OBJECT_HANDLE	hEquipmentHandle;  // handle de l'objet equipement
	UCHAR					aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR					aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];	
	// utiliser pour les demandes d'historique

	//requete en cour
	PVOID  pRequest; 
	USHORT usRid;
	ULONG ulLength;
	USHORT usPriority;

	// sauvegarde de la requete de manière temporaire avant
	// de recopier dans le pointeur de la requete courante
	// ou de la pile
	DEVIO_MUTEX hMutexRequest; // MUTEX de protection 
						 // (pour controle entre requete du serveur/de la pile)

	DEVIO_STATEMACHINE_HANDLE hStateMachine;			//handle de l'automate logiciel
	DEVIO_MUTEX				hMutexAutomate;					//MUTEX de protection de l'automate
	CHAR   achNameStateMachine[DEVIO_LEN_ADDRESS_EQUIPMENT+DEVIO_LEN_CALL_ADDRESS+1];

	ULONG	ulPile;					// pile FIFO pour les requetes
	ULONG	ulPilePRIO;				// pile FIFO prioritaire pour les requetes CNX/DSCNX

	UINT uiNbRequestReceive;
	UINT uiNbRequestReturn;
	UINT uiNbRequestEmpile;
	UINT uiNbRequestDepile;	
	UINT uiNbElementInPile;

	UINT uiNbRequestEmpilePRIO;
	UINT uiNbRequestDepilePRIO;	
	UINT uiNbElementInPilePRIO;

	//PROTOCOLE---------------------------------------------------------------------------

	ULONG	ulTimeOut;	//timeout de l'equipement
	USHORT  usMaxRetry; //nombre de reprise
	USHORT  usCurrentRetry; //nombre de reprise en cour;
//JR
	USHORT  usCmpMaxRetry;		//nombre d'erreur de protocole
	USHORT	usNbRetryInCurrentCnx; //nombre de retry dans cette connexion

 
	USHORT				usLenLPDUSend; // taille du PDU associé au DATA émise
	UCHAR				abyLPDUSend[LEN_BUFFER_LPDU+1]; // PDU à emettre
	USHORT				usLenLPDUReceive; // taille du PDU associé au DATA reçue
	PSZ					pszLPDUReceive;

	//adresse equipement n'est pas transmise lors d'un appel entrant
	//le EASY ne le supporte pas
	BOOL bIncoming;
	//Info pour histo J
	BOOL   bUseIndexJ;
	UCHAR  aucIndexJ[20]; 
	BOOL	bUseAckJ;

	//Info pour Histo T
	INT iNumberSamplingT;

	//requete en cours pour auto-decouverte ou programme horaire
	PVOID  pRequestForDiscoveryOrFile; 
	USHORT usRidForDiscoveryOrFile;

	//info pour auto-decouverte
	BOOL   bItemOPCRealTime;
	USHORT usNumRessForDiscovery; // N° de ressource en cours d'autodécouverte
	USHORT usNumRessStart; // N° de ressource initiale
	USHORT usNumRessEnd; // N° de ressource finale
	USHORT usNumTraceForDiscovery; // N° de trace en cours d'autodécouverte
	USHORT usNumTraceStart; // N° de trace initiale
	USHORT usNumTraceEnd; // N° de trace finale
	USHORT usNbRessInReq;		// Nombre ressources demandées à chaque requete
	USHORT usNbTraceInReq;		// Nombre traces demandées à chaque requete
	USHORT usNbRessInEqt;			// Nombre ressources paramétrées
	// sauvegarde des infos découvertes
	PDISCOVERY_RECORD_RESS_REQUEST		psDiscoveryRessRequest; // Les ressources
	USHORT usTypeEqt;		// type d'équipement 0 = FORCE, 1 = CLIP cf type d'appareil de la requete REF?
	CHAR	achVersion[LEN_VERSION+1];	// version
	// infos pour réponse au serveur
	DEVIO_DISCOVERY_OBJECT_HANDLE		HandleEquipementDiscovery;
	USHORT	usIndice;		// N° de demande requête Etat. Utile pour affectation nom des blocs
	
	//requete en cours pour programme horaire
//	PVOID  pRequestForFile; 
//	USHORT usRidForFile;

	//info de lecture ou ecriture programme horaire
	BOOL   bReadProg;
	//info pour programme horaire
	USHORT usNumProgForFile; // N° de programme en cours
	USHORT usNumProgStart; // N° de programme initial
	USHORT usNumProgEnd; // N° de programme final
	PDEVIO_TIME_ZONE_PLANNING pPlanningEncours;
	//info pour Exception du programme horaire
	USHORT usNumListExceptForFile; // N° de Exception en cours
	USHORT usNumListExceptStart; // N° de Exception initial
	USHORT usNumListExceptEnd; // N° de Exception final
	// sauvegarde des infos découvertes pour programme horaire
	PEXCEPTION_RECORD_REQUEST		psException1Request; // Les exceptions pour liste 1
	PEXCEPTION_RECORD_REQUEST		psException2Request; // Les exceptions pour liste 2

	PPROG_HORAIRE_RECORD_RESS		psRessProgHoraire; // Les ressources de type planning quotidien ou hebdo
	USHORT usNumRessForProg; // N° de ressource en cours 
	USHORT usNumRessStartProg; // N° de ressource initiale
	USHORT usNumRessEndProg; // N° de ressource finale
	USHORT usNbRessInReqProg;		// Nombre ressources demandées à chaque requete

	// infos pour réponse au serveur pour programme horaire
	PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder;

	UCHAR ucEquipType;
	USHORT usVersion;
	BOOL bAcquitAlarmeAFaire;
	BOOL bAcquitAlarmeEnCours;

	BOOL bQueryTypeT;
	ULONG ulNbPas;

	UCHAR   aucAckJ[DEVIO_NAME_LAYER+1];

}DEVIO_EQUIP_WIT,*PDEVIO_EQUIP_WIT;


// Elément d'une liste
typedef	 struct s_DEVIO_LIST_CAll_ADDRESS{
	UCHAR				aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];	
	struct s_DEVIO_LIST_CAll_ADDRESS	*psNextElt;
}_DEVIO_LIST_CAll_ADDRESS, *_PDEVIO_LIST_CAll_ADDRESS ;

// context de données de tous les équipements confondus, tout canal confondu.
typedef struct _WITContextChannel{
	// identification du canal
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];// nom de la couche inférieure : exe RS232,TAPI
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	// Call adress if RTC, ISDN... in use
    UCHAR				aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; 

	DEVIO_MUTEX			hSemQueueSENDRECEIVE;			// synchro entre les trhead récept, timer et send

	USHORT				usIdxTimer;				  // timer associé aux time out des automates
	ULONG				ulIdx;                    //index du timer en cour 

	DEVIO_MUTEX				hMutexAutomate;					//MUTEX de protection de l'automate
	DEVIO_STATEMACHINE_HANDLE hStateMachine;  // automate de communicatioon associé au dialogue sur le canal
	CHAR   achNameStateMachine[DEVIO_NAME_LAYER+DEVIO_LEN_ADDRESS+DEVIO_LEN_CALL_ADDRESS+1];

	USHORT usIndiceCurrentEq; // indice du contexte equipement
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1]; 
	ULONG  ulCurrentTimeOut;						   //timeout de l'équipement
	USHORT usIndiceChannel;
	PULONG pulPileSEND;					// pile FIFO pour les différente trames          
	BOOL	bStartReponse;
	BOOL	bESCW06;
	USHORT				usLenLPDUReceive; // taille du PDU associé au DATA reçue
	ULONG				ulSizeBufferLPDUReceive;				
	PSZ					pszLPDUReceive;
	USHORT				usLenLPDUSend; // PDU associé au DATA reçue
	UCHAR				abyLPDUSend[LEN_BUFFER_LPDU+1]; // PDU envoyer
	BOOL				bRetryIncomingIdent;
	BOOL				bUnsollIdent;
	BOOL				bIsTCPIP;
	_PDEVIO_LIST_CAll_ADDRESS pListCallAddressForServerTCPIP;


		
}WIT_CONTEXT_CHANNEL, *PWIT_CONTEXT_CHANNEL;


// structure entete requete histo de type T ou Trace
typedef struct _sDevIoReqT {
	UCHAR	aucAddress[DEVIO_LEN_ADDRESS+1]; // adresse trace
	USHORT	usTypeorNbPas;		// Type TOR ou ANA pour T ou nombre de pas pour TRACE
	CHAR	cEtatTrace;			// M pour en Marche A pour Arret
	ULONG	ulPas;				// pas d'echantillonage en seconde
	ULONG	ulTempsPlusRecent;  // date de l'echantillon le plus recent en seconde
	USHORT  usNbChpsEntete;		// sauvegarde le nb de separateur de champs de l'entete
	BOOL	bEnteteReq;			// TRUE si fin entete sinon FALSE
	ULONG	ulNbValeur;
	CHAR	achTempsPlusRecent[LEN_DATE_J]; // date de l'echantillon le plus recent
}DEVIO_REQ_T,*PDEVIO_REQ_T;

typedef struct _WITFieldReceive{
	// champs d'une reponse a une lecteur
	CHAR				acField[MAX_PATH+1];// nom de la couche inférieure : exe RS232,TAPI
}WIT_FIELD_RECEIVE, *PWIT_FIELD_RECEIVE;

// structure entete requete histo de type J (Journal)
typedef struct _sDevIoReqJ {
	CHAR	achIndex[LEN_INDEX_J];
	CHAR	achDate[LEN_DATE_J];
	CHAR	achIDSite[LEN_SITEID_J];
	CHAR	achNomSite[LEN_NOMSITE_J];
	CHAR	achIDPoint[LEN_POINTID_J];
	CHAR	achNomPoint[LEN_NOMPOINT_J];
	CHAR	achStatut[LEN_STATUT_J];
	CHAR	achValeur[LEN_VALEUR_J];
	CHAR	achAttribut[LEN_ATTRIBUT_J];
	CHAR	achInfo[LEN_INFO_J];

}DEVIO_REQ_J,*PDEVIO_REQ_J;

// context de données de type histo.
typedef struct _WITContextHisto{

	USHORT				usLenLPDUReceive;       
	PSZ				pszLPDUReceive;
	_DEVIO_OBJECT_HANDLE	hEquipmentHandle;	// handle de l'objet equipement
	UCHAR					aucNameEqt[DEVIO_LEN_OBJECT_NAME+1]; // Nom de l'objet equipement
	DEVIO_REQ_T			stEnteteT;  
	DEVIO_REQ_J			stEnteteJ;
	HANDLE				hHistoricalHandle;

	_DEVIO_HISTO_RECORD sRecord;

}WIT_CONTEXT_HISTO, *PWIT_CONTEXT_HISTO;

typedef struct s_WitSaveReadWriteHistoricalRecord{
	USHORT					usNumberOfRecords;
	_DEVIO_HISTO_RECORD		sRecord[1]; 
}WIT_SAVE_HISTORICAL_RECORD,*PWIT_SAVE_HISTORICAL_RECORD;


#endif






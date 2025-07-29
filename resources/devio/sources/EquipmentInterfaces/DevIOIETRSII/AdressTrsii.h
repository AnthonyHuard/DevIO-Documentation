//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _trsiiie_adresstrii_h_
#define _trsiiie_adresstrii_h_

namespace DevIO { namespace TrsIIIE
{
#define EQU_DOMINNO			"DOMINNO"
#define EQU_EASY			"EASY"
#define EQU_FORCE			"FORCE"
#define EQU_CLIP			"CLIP"

#define ADR_IDENT			"IDENT"
#define ADR_IDENT_APP		"IDENTITE_IDENT"
#define ADR_VERSION_LOG		"VERSION_SOFT_IDENT"
#define ADR_TYPE_APP		"TYPE_EQT_IDENT"
#define ADR_TYPE_APP_LIB	"LIBELLE_EQT_IDENT"
	
#define ADR_ACCES			"ACCES"
#define ADR_RESS			"RESS"
#define ADR_ETAT			"ETAT"
#define ADR_EVEN			"EVEN"
#define ADR_STATUT			"STATUT"
#define ADR_EVEN_STATUT		"EVENSTATUT"
#define ADR_ACQUIS			"ACQUIS"
#define ADR_DATE			"DATE"
#define ADR_TIME			"TIME"
#define ADR_DATE_TIME		"D"
#define ADR_ACQUIS			"ACQUIS"
#define ADR_REF				"REF"
#define ADR_TP				"TP"
#define ADR_TRACE			"TRACE"
#define ADR_T				"T"
#define ADR_J				"J"
#define ADR_PB				"PB"
#define ADR_PE				"PE"
#define ADR_ERESS			"eRESS"
#define ADR_ERESSL			"eRESSL"

#define ADR_STATUT			"STATUT"
#define	ADR_STATUT_CODE		"CODE_STATUT"
#define	ADR_STATUT_CODE_STR	"CODE_STR_STATUT"
#define	ADR_STATUT_NIVEAU	"NIVEAU_STATUT"
#define	ADR_STATUT_ZONES	"ZONES_STATUT"

#define JOURNAL				"Journal"
#define MESURE				"Mesure"
#define TRACE				"Trace_"
#define BLOCK_J				"Block_J"
#define BLOCK_M				"Block_M"
#define BLOCK_T				"Block_T"

#define DEFAUT_ADRESS_TRACE "_T"	
#define DEFAUT_ADRESS_RESS "_R"
#define DEFAUT_NOM_TRACE	"F00"

#define ADR_BLOC_HISTO	(Interface::global().ihdc() ? BLOCK_J:BLOCK_J)

#define RESS_NON_UTILISEE	"Ressource Non Utilisee..."


#define CALL_ADR_INCOMING_CALL	"<INCOMINGCALL>"
#define EQU_ADR_INCOMING_CALL	"?Incoming"

#define ESPACE				" ";

}}
#endif
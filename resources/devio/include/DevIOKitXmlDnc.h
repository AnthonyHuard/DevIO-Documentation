
#ifndef _H_DEVIOKITXMLDNC_H_
#define _H_DEVIOKITXMLDNC_H_
/******************************************************************************/
/**																		     **/
/** NOM DU FICHIER: DevIOKitXmlDnc.H			V1.0						 **/
/**																		     **/
/**   COMMENTAIRES:														     **/
/**																		     **/
/**   Fichier du Kit de développement pour VISUAL C++ Microsoft WINDOWS		 **/
/**																		     **/
/**   Le fichier doit être inclu dans les logiciels sources des interfaces	 **/
/**   equipements  gérant le transfert de fichiers vers ou depuis			 **/
/**	  les machines-outils à commande numérique								 **/
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit DevIO.														 **/
/**																		     **/
/**   LIBRAIRIE:															 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOKIT.lib	DEVIOKIT.DLL						 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog  -							2000-2017					 **/
/**--------------------------------------------------------------------------**/	
/**	Historique des évolutions de l'API :									 **/
/**--------------------------------------------------------------------------**/	
/** Propriété de TECHNILOG. Produit déposé APP								 **/
/******************************************************************************/

#include "DevIOKit.h"

#ifdef __cplusplus
#ifndef DEVIO_NO_XML_DEFINES
#include <string>
#endif

extern "C" {
#endif // __cplusplus

#define DEVIO_XML_DNC_NODE_FILE_DNCOPERATION				"DncOperation"

#define DEVIO_XML_DNC_NODE_FILEOPERATION					"FileOperation"
#define DEVIO_XML_DNC_NODE_ORIGIN							"Origin"
#define DEVIO_XML_DNC_NODE_DESTINATION						"Destination"
#define DEVIO_XML_DNC_NODE_FILE								"File"
#define DEVIO_XML_DNC_NODE_MACHINE							"Machine"
#define DEVIO_XML_DNC_NODE_SAP								"SAP"
#define DEVIO_XML_DNC_NODE_TRANSFERMODE						"TransferMode"
#define DEVIO_XML_DNC_NODE_RESULT							"Result"
#define DEVIO_XML_DNC_ATTRIBUT_FIDNUMBER					"FIDNumber"
#define DEVIO_XML_DNC_ATTRIBUT_PART							"part"
#define DEVIO_XML_DNC_ATTRIBUT_TYPE							"type"
#define DEVIO_XML_DNC_ATTRIBUT_VERSION						"version"

#define  DEVIO_DNC_CMD_SEP_CHAR								' '

#ifdef __cplusplus
}

#endif // __cplusplus

#endif /* _H_DEVIOKITXMLDNC_H_ */

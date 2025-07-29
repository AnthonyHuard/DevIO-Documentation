//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef IESintonyEquipments_h
#define IESintonyEquipments_h

#include "IESintonyEquipmentId.h"
#include "IESintonyEquipment.h"
#include "DevIoKitMemory.h"
#include <map>

typedef DevIOSharedPtr<IESintonyEquipment> IESintonyEquipmentPtr;

//-----------------------------------------------------------------------------
/// @brief Représente la liste des équipements connectés.
class IESintonyEquipments
{
	private:
		typedef std::map<IESintonyEquipmentId, IESintonyEquipmentPtr> EquipmentList;

	public:
		typedef EquipmentList::iterator EquipmentIterator;
		typedef std::pair<EquipmentIterator, bool> GetEquipmentResult;

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		EquipmentIterator find(const IESintonyEquipmentId & id);

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		/// Si l'équipement n'existe pas, il est créé.
		GetEquipmentResult get(const IESintonyEquipmentId & id);

		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase(EquipmentIterator equipmentIterator);

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();
		
		/// Retourne true si il n'y a pas d'équipement connecté
		bool empty() const;

	private:
		EquipmentList m_equipments;
};

#endif // IESintonyEquipments_h

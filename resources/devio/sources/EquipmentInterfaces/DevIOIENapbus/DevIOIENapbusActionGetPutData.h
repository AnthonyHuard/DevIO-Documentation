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

#ifndef DevIOIENapbusActionGetPutData_h
#define DevIOIENapbusActionGetPutData_h

#include "DevIOIENapbusActionReadWriteData.h"

class DevIOParameter;

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture ou d'écriture de données (sans requête DevIO)
class DevIOIENapbusActionGetPutData : virtual public DevIOIENapbusActionReadWriteData
{
	public:
		~DevIOIENapbusActionGetPutData();

		USHORT numberOfData() const;

		/// @brief Défini le paramètre parameterId avec parameterValue dans l'adresse du bloc
		BOOL setBlocAddress(
			int parameterId,
			const std::string & parameterValue
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans l'adresse du bloc
		BOOL setBlocAddress(
			int parameterId,
			long parameterValue
			);

		/// @brief Défini le paramètre parameterId avec la valeur de parameter dans l'adresse du bloc
		BOOL setBlocAddress(
			int parameterId,
			const DevIOParameter & parameter
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans les paramètres du bloc
		BOOL setBlocParameter(
			int parameterId,
			const std::string & parameterValue
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans les paramètres du bloc
		BOOL setBlocParameter(
			int parameterId,
			long parameterValue
			);

		/// @brief Défini le paramètre parameterId avec la valeur de parameter dans les paramètres du bloc
		BOOL setBlocParameter(
			int parameterId,
			const DevIOParameter & parameter
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans l'adresse de la donnée usDataIndex
		BOOL setDataAddress(
			USHORT usDataIndex,
			int parameterId,
			const std::string & parameterValue
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans l'adresse de la donnée usDataIndex
		BOOL setDataAddress(
			USHORT usDataIndex,
			int parameterId,
			long parameterValue
			);

		/// @brief Défini le paramètre parameterId avec la valeur de parameter dans l'adresse de la donnée usDataIndex
		BOOL setDataAddress(
			USHORT usDataIndex,
			int parameterId,
			const DevIOParameter & parameter
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans les paramètres de la donnée usDataIndex
		BOOL setDataParameter(
			USHORT usDataIndex,
			int parameterId,
			const std::string & parameterValue
			);

		/// @brief Défini le paramètre parameterId avec parameterValue dans les paramètres de la donnée usDataIndex
		BOOL setDataParameter(
			USHORT usDataIndex,
			int parameterId,
			long parameterValue
			);

		/// @brief Défini le paramètre parameterId avec la valeur de parameter dans les paramètres de la donnée usDataIndex
		BOOL setDataParameter(
			USHORT usDataIndex,
			int parameterId,
			const DevIOParameter & parameter
			);

		/// @brief Défini le type DevIO pour la donnée usDataIndex
		VOID setDataType(USHORT usDataIndex, USHORT usType, USHORT usLengthMax = 0);

		/// @brief Retourne le status de la 1ère variable qui n'est pas DEVIO_OK, ou retourne DEVIO_OK
		USHORT getState() const;

	protected:
		DevIOIENapbusActionGetPutData();

	private:
		BOOL setParameter(
			int parameterId,
			const std::string & parameterValue,
			PSZ pszAddress,
			size_t addressSize
			);

		BOOL setParameter(
			int parameterId,
			long parameterValue,
			PSZ pszAddress,
			size_t addressSize
			);

		BOOL setParameter(
			int parameterId,
			const DevIOParameter & parameter,
			PSZ pszAddress,
			size_t addressSize
			);
};

#endif // DevIOIENapbusActionGetPutData_h

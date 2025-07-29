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

#ifndef DevIoKitAutoRequest_h
#define DevIoKitAutoRequest_h

#include "DevIoKitMutex.h"

#include <string>

//-----------------------------------------------------------------------------
/// @brief Représente une requête reçu du serveur
class DEVIO_KIT DevIOAutoRequestGeneric
{
	public:
		/// @brief Emet le compte rendu vers le serveur
		~DevIOAutoRequestGeneric();

		/// @brief Attend qu'une requête soit reçu du serveur
		///
		/// Example: \n
		/// @code
		/// DevIOAutoRequest<DEVIO_SRV_HEADER> request
		///    = DevIOAutoRequestGeneric::waitForRequest(szInternalName, szServerName, usErreur);
		/// @endcode
		/// @return La requête générique reçu du serveur, ou 0 en cas d'erreur.
		static DevIOAutoRequestGeneric * waitForRequest(
			const char * szInternalName,			///< Nom de la queue de récéption
			const char * szServerName,				///< Nom de la queue d'émission
			e_DEVIO_Status & usErreur,				///< Retourne le code d'erreur
			USHORT usWaitMode = DEVIO_REQUEST_WAIT,	///< Mode d'attente
			bool trace = true						///< Indique s'il faut tracer les requêtes et leurs réponses
			);

		/// @brief Créer une requête vide qui ne sera pas acquitée à sa destruction
		static DevIOAutoRequestGeneric * createEmptyRequest(USHORT usRid, ULONG ulLength);

	private:
		DevIOAutoRequestGeneric(const char * szServerName,
								const char * szSource,
								USHORT usRid,
								PVOID pData,
								ULONG ulLength,
								USHORT usPriority,
								ULONG ulId,
								bool trace);

		DevIOAutoRequestGeneric(USHORT usRid, ULONG ulLength);

		void sendUnsolicited(USHORT rid);

		void incrementRefCount();
		UINT decrementRefCount();

		UINT	m_refCount;							///< Compteur de référence
		DevIOMutex m_refCountMutex;					///< Protection du compteur de référence
		bool	m_trace;							///< Indique s'il faut tracer la requête et sa réponse
		bool	m_dontSendAck;						///< Indique qu'il ne faut pas acquitter la reqête

		const	std::string m_szServerName;			///< Nom de la queue d'émission
		const	std::string m_szSource;				///< émetteur de la requête
		USHORT	m_usRid;							///< identifiant de la requête
		ULONG	m_ulLength;							///< longueur de la requête
		USHORT	m_usPriority;						///< priorité de la requête
		ULONG	m_ulId;								///< Identifiant unique de la requete
		PVOID	m_pData;							///< pointeur sur les données de la requête

	friend class DevIOAutoRequestBase;
};

//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOAutoRequestBase
{
	public:
		BOOL valid() const;
		void clear();
		USHORT rid() const;
		USHORT priority() const;
		ULONG length() const;
		const char * source() const;
		void dontSendAck();
		void sendUnsolicited(USHORT rid);

	protected:
		DevIOAutoRequestBase();
		DevIOAutoRequestBase(DevIOAutoRequestGeneric * pGenericRequest);
		DevIOAutoRequestBase(const DevIOAutoRequestBase & rhs);
		~DevIOAutoRequestBase();
		DevIOAutoRequestBase & operator=(const DevIOAutoRequestBase & rhs);

		PVOID data() const;

	private:
		DevIOAutoRequestGeneric * m_pGenericRequest;
};

//-----------------------------------------------------------------------------
/// @brief Représente une requête typée reçu du serveur
template <class RequestType>
class DevIOAutoRequest : public DevIOAutoRequestBase
{
	public:
		DevIOAutoRequest()
		{}

		DevIOAutoRequest(const DevIOAutoRequestBase & rhs)
		: DevIOAutoRequestBase(rhs)
		{}

		DevIOAutoRequest(DevIOAutoRequestGeneric * pGenericRequest)
		: DevIOAutoRequestBase(pGenericRequest)
		{}

		~DevIOAutoRequest()
		{}

		DevIOAutoRequest & operator=(const DevIOAutoRequestBase & rhs)
		{
			DevIOAutoRequestBase::operator=(rhs);
			return *this;
		}

		/// @brief Retourne un pointeur typé sur les données de la requête
		RequestType * data()
		{ return static_cast<RequestType *>(DevIOAutoRequestBase::data()); }

		/// @brief Retourne un pointeur typé sur les données de la requête
		RequestType * operator->()
		{ return static_cast<RequestType *>(DevIOAutoRequestBase::data()); }

		/// @brief Retourne un pointeur typé sur les données de la requête
		const RequestType * operator->() const
		{ return static_cast<const RequestType *>(DevIOAutoRequestBase::data()); }
};

#endif // DevIoKitAutoRequest_h

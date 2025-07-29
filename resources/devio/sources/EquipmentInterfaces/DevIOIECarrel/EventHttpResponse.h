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

#ifndef _carelie_EventHttpResponse_h
#define _carelie_EventHttpResponse_h

#include "Event.h"
#include "EquipmentId.h"

namespace DevIO { namespace CarelIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement d'auto-découverte
	class EventHttpResponse : public Event
	{
		public:
			EventHttpResponse(const EquipmentId &id, std::exception_ptr e);
			EventHttpResponse(const EquipmentId &id, const long &httpStatus);
			EventHttpResponse(const EquipmentId &id, const long &httpStatus, const std::string& value, long upl, long dnl);

			bool hasError() const { return !(m_error == nullptr); }

			std::exception_ptr error() const { return m_error; }
			long httpStatus() const { return m_httpStatus; }
			const std::string& xmlValue() const { return m_value; }

			std::string errorMessage() const;
			std::string xmlText() const;
			long uploadSize() const { return m_uploadSize; }
			long downloadSize() const { return m_downloadSize; }

		protected:
			virtual void clean();
			virtual void process();

			EquipmentId m_id;
			std::exception_ptr m_error;
			long m_httpStatus;
			std::string m_value;
			long m_uploadSize;
			long m_downloadSize;
	};

} }

#endif

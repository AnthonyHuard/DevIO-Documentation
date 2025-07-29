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

#ifndef _lacbusie_Error_h_
#define _lacbusie_Error_h_

#include "DevIoKitMemory.h"
#include "DevIOKitFormat.h"
#include <sstream>

namespace DevIO { namespace LacbusIE
{

	class Error
	{
		public:
			virtual ~Error() {}
			virtual void writeTo(std::ostream & os) const = 0;
			std::string why() const
			{
				std::ostringstream oss;
				writeTo( oss );
				return oss.str();
			}

		friend std::ostream & operator<<(std::ostream & os, const Error & rhs)
		{
			rhs.writeTo( os );
			return os;
		}
	};

	template <class DerivedError>
	class ErrorMessage : public Error
	{
		public:
			ErrorMessage(const char * format)
				: m_format( new DevIO::kit::Format(format) )
			{
			}

			template <class T>
			DerivedError & operator%(const T & rhs)
			{
				*m_format % rhs;
				return static_cast<DerivedError &>( *this );
			}

			virtual void writeTo(std::ostream & os) const
			{
				os << *m_format;
			}

		private:
			DevIOSharedPtr< DevIO::kit::Format > m_format;
	};

	#define DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorClass ) \
		class ErrorClass : public ErrorMessage<ErrorClass> \
		{ \
			public: \
				ErrorClass(const char * format) \
					: ErrorMessage<ErrorClass>( format ) \
				{ \
				} \
		};

	class ErrorMessageVC6Hack
	{
		// Cette classe force la déclaration du template DevIO::kit::Format.
		// Sans cette classe dans ce fichier, VC6 ne trouve pas
		// std::ostream & operator<<(std::ostream & os, const FormatVC6Hack & rhs)
		// défini dans "DevIOKitFormat.h"
		void unused()
		{
			DevIO::kit::Format vc6Hack("");
		}
	};

	class ErrorSystem : public ErrorMessage<ErrorSystem>
	{
		public:
			typedef ErrorMessage<ErrorSystem> BaseClass;

			ErrorSystem(unsigned long aErrorCode, const char * functionCall);
			virtual void writeTo(std::ostream & os) const;

			static std::string errorCodeToText(unsigned long aErrorCode);

			const unsigned long errorCode;
	};

} }

#endif // _lacbusie_Error_h_

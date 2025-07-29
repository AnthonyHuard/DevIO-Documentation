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

#ifndef DevIoKitError_h
#define DevIoKitError_h

#include "ServError.h"
#include "DevIOKit.h"

namespace DevIO
{
namespace kit
{

	/// @brief Classe de base des exceptions ErrorStatus
	class DEVIO_KIT ErrorStatusBase
	{
		public:
			e_DEVIO_Status status;	///< Statut de l'erreur DevIO
	};

	/// @brief Classe de base paramétrée des exceptions qui correspondent à une erreur DevIO.
	/// Le paramètre DerivedError doit être la classe instanciée à partir du template ErrorStatus.
	/// Le paramètre optionnel BaseClass doit être une classe dérivée de ServNT::Error.
	/// 
	/// Exemple d'utilisation: \n
	/// @code
	/// #include "DevIoKitError.h"
	/// 
	/// class MyError : public ServNT::Error {};
	/// class MyErrorStatus : public DevIO::kit::ErrorStatus<MyErrorStatus, MyError> {};
	/// 
	/// int main(int argc, char *argv[])
	///    {
	///    const char * param = "Mon parametre";
	///    throw MyErrorStatus::create( DEVIO_NO_OK, "MaFonction(%s)" ) % param;
	///    
	///    return 0;
	///    }
	/// @endcode
	/// 
	template <class DerivedError, class BaseClass = ServNT::Error>
	class ErrorStatus : public ErrorStatusBase, public ServNT::ErrorMessage<DerivedError, BaseClass>
	{
		private:
			typedef ServNT::ErrorMessage<DerivedError, BaseClass> ParentClass;

		public:
			static DerivedError create(
				USHORT aStatus,				///< [in] Statut de l'erreur DevIO
				const char * functionCall	///< [in] Nom de la fonction qui à retourné le statut d'erreur
				)
			{
				DerivedError derivedError;
				derivedError.init2( static_cast<e_DEVIO_Status>(aStatus), functionCall );
				return derivedError;
			}

			virtual void writeTo(std::ostream & os) const
			{
				os	<< std::noshowbase << std::uppercase
					<< "ErrorStatus " << DevIOStatus2Text(status) << " in ";

				ParentClass::writeTo( os );
			}

		protected:
			void init2(e_DEVIO_Status aStatus, const char * functionCall)
			{
				ParentClass::init( functionCall );
				status = aStatus;
			}
	};

} // namespace kit
} // namespace DevIO

#endif // DevIoKitError_h

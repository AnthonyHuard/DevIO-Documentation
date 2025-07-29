//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _rotronicRMSie_ErrorCurl_h_
#define _rotronicRMSie_ErrorCurl_h_

namespace DevIO { namespace rotronicRMSIE{

	class ErrorCurl : public ServNT::Error {};
	class ErrorCurlMessage : public ServNT::ErrorMessage<ErrorCurlMessage, ErrorCurl> {};
	class ErrorCurlSystem : public ServNT::ErrorSystem<ErrorCurlSystem, ErrorCurl> {};
	class ErrorCurlEasy : public ServNT::ErrorMessage<ErrorCurlEasy, ErrorCurl>
	{
		public:
			static ErrorCurlEasy create(CURLcode aCurlCode,	const char * functionCall);
			virtual void writeTo(std::ostream & os) const;

			mutable CURLcode curlCode;	///< Code d'erreur

		protected:
			void init(CURLcode aCurlCode, const char * functionCall);
	};

	class ErrorCurlMulti : public ServNT::ErrorMessage<ErrorCurlMulti, ErrorCurl>
	{
		public:
			static ErrorCurlMulti create(CURLMcode aCurlMultiCode,	const char * functionCall);
			virtual void writeTo(std::ostream & os) const;

			mutable CURLMcode curlMultiCode;	///< Code d'erreur

		protected:
			void init(CURLMcode aCurlMultiCode, const char * functionCall);
	};
}}
#endif
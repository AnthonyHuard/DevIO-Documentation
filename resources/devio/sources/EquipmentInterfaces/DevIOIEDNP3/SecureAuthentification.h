//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_SecureAuthentification_h
#define _dnp3_SecureAuthentification_h

#include "Event.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace DNP3IE {

	// class SecureAuthentification
	class SecureAuthentification
	{
		public:

			typedef struct pw_cb_data
			{
				const void* password;
				const char* prompt_info;
			} PW_CB_DATA;

			typedef std::unordered_map<std::string, TMWTYPES_UCHAR> mapAuthMethod;
			typedef std::unordered_map<std::string, TMWTYPES_USHORT> mapAuthRole;

		
			static bool addAuthUser(SessionStruct& sessionStruct, TMWTYPES_BOOL operateInV2Mode, const std::string& equipmentAddress);

			static void updateKeySymCallback(void* pUserCallbackParam, DNPCHNL_RESPONSE_INFO* pResponse);
			static void updateKeyAsymCallback(void* pUserCallbackParam, DNPCHNL_RESPONSE_INFO* pResponse);

			static void symmetricUpdateKey(SessionStruct& sessionStruct, const std::string& equipmentAddress);
			static void asymmetricUpdateKey(SessionStruct& sessionStruct, const std::string& equipmentAddress);
		
		private:
			static bool getKeyData(void* pCryptoHandle, TMWCRYPTO_KEY* pKey,
				void* pKeyHandle, TMWTYPES_UCHAR* pKeyData, TMWTYPES_USHORT* pKeyLength);
			static int passwordCallback(char* buf, int bufsiz, int verify,
				PW_CB_DATA* cb_data);
			static bool genDigitalSignature(
				void* pCryptoHandle,
				TMWTYPES_ULONG       algorithm,
				TMWCRYPTO_KEY* pKey,
				TMWTYPES_UCHAR* pData,
				TMWTYPES_USHORT      dataLength,
				TMWTYPES_UCHAR* pSignatureData,
				TMWTYPES_USHORT* pSignatureLength);

			
			static void sendUpdateKey(SessionStruct& sessionStruct);
			static void unsolCallback(void* param, MDNPSESN_UNSOL_RESP_INFO* response);
			static const mapAuthMethod m_mapOfMethod;	
			static const mapAuthRole m_mapOfRole;
	};
}}
#endif

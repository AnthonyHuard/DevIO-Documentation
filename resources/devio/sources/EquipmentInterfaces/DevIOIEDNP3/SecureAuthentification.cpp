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

#include "stdafx.h"
#include "SecureAuthentification.h"

#include "openssl/e_os2.h"
#include "openssl/ssl.h"
#include "openssl/aes.h"

namespace DevIO { namespace DNP3IE {

const SecureAuthentification::mapAuthMethod SecureAuthentification::m_mapOfMethod = {
				{ "RSA1024_SHA1", DNPAUTH_KEYCH_ASYM_RSA1024_SHA1 },
				{ "RSA2048_SHA256", DNPAUTH_KEYCH_ASYM_RSA2048_SHA256 },
				{ "RSA3072_SHA256", DNPAUTH_KEYCH_ASYM_RSA3072_SHA256 },
				{ "RSA1024_RSA_SHA1", DNPAUTH_KEYCH_ASYM_RSA1024_RSA_SHA1 },
				{ "RSA2048_RSA_SHA256", DNPAUTH_KEYCH_ASYM_RSA2048_RSA_SHA256 },
				{ "RSA3072_RSA_SHA256", DNPAUTH_KEYCH_ASYM_RSA3072_RSA_SHA256 },
				{ "SYMAES128_SHA1", DNPAUTH_KEYCH_SYMAES128_SHA1 },
				{ "SYMAES256_SHA256", DNPAUTH_KEYCH_SYMAES256_SHA256 },
				{ "SYMAES256_GMAC", DNPAUTH_KEYCH_SYMAES256_GMAC }
};

const SecureAuthentification::mapAuthRole SecureAuthentification::m_mapOfRole = {
				{ "SINGLEUSER", DNPAUTH_USER_ROLE_SINGLEUSER },
				{ "RBACMNT", DNPAUTH_USER_ROLE_RBACMNT },
				{ "SECAUD", DNPAUTH_USER_ROLE_SECAUD },
				{ "SECADM", DNPAUTH_USER_ROLE_SECADM },
				{ "INSTALLER", DNPAUTH_USER_ROLE_INSTALLER },
				{ "ENGINEER", DNPAUTH_USER_ROLE_ENGINEER },
				{ "OPERATOR", DNPAUTH_USER_ROLE_OPERATOR },
				{ "VIEWER", DNPAUTH_USER_ROLE_VIEWER }
};

template<typename T, int size>
bool decodeKeyString(const std::string& keyString, const std::string& equipmentAddress, T(&key)[size])
{
	if (keyString.length() % 2 == 1)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\naddAuthUser : Invalid hexadecimal String supplied for equipement %s\n") % equipmentAddress;
		return false;
}

	for (size_t i = 0; i < keyString.length(); i += 2)
		sscanf(keyString.substr(i, i + 2).c_str(), "%02hhX", &key[i / 2]);

	return true;
}

void requestCallback(void* errorStatus, DNPCHNL_RESPONSE_INFO* pResponse)
{
	TMWTARG_UNUSED_PARAM(errorStatus);
	switch (pResponse->status)
	{
	case DNPCHNL_RESP_STATUS_SUCCESS:
	case DNPCHNL_RESP_STATUS_INTERMEDIATE:
	case DNPCHNL_RESP_STATUS_TIMEOUT:
	default:
		break;
	}
}

void SecureAuthentification::updateKeySymCallback(void* pUserCallbackParam, DNPCHNL_RESPONSE_INFO* pResponse)
{
	TMWTARG_UNUSED_PARAM(pUserCallbackParam);
	std::string equipmentAddress(static_cast<char*>(pUserCallbackParam));
	if (equipmentAddress.empty())
		return;

	// pResponse->status will indicate if request was successful, timed out or otherwise failed.
	// Secure Authentication, Failed, MAC value does not match 
	// Secure Authentication, Failed key update
	switch (pResponse->status)
	{
	case DNPCHNL_RESP_STATUS_SUCCESS:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Update Key change request -> Response status RESP_STATUS_SUCCESS\n")
				% equipmentAddress;

			auto it = Interface::global().sessionMap().find(equipmentAddress);
			if (it == Interface::global().sessionMap().end())
				return;

			SessionStruct& sessionStruct = it->second;
			if (sessionStruct.session == TMWDEFS_NULL
				|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
				|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
				return;

			// Send update key change.
			sendUpdateKey(sessionStruct);
		}
		break;
	case DNPCHNL_RESP_STATUS_INTERMEDIATE:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_INTERMEDIATE\n")
			% equipmentAddress;
		break;
	case DNPCHNL_RESP_STATUS_TIMEOUT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_TIMEOUT\n")
			% equipmentAddress;
		break;
	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_FAILURE\n")
			% equipmentAddress;
		break;
	}
}

void SecureAuthentification::updateKeyAsymCallback(void* pUserCallbackParam, DNPCHNL_RESPONSE_INFO* pResponse)
{
	TMWTARG_UNUSED_PARAM(pUserCallbackParam);
	std::string equipmentAddress(static_cast<char*>(pUserCallbackParam));
	if (equipmentAddress.empty())
		return;

	// pResponse->status will indicate if request was successful, timed out or otherwise failed.
	// Secure Authentication, Failed, MAC value does not match 
	// Secure Authentication, Failed key update
	switch (pResponse->status)
	{
	case DNPCHNL_RESP_STATUS_SUCCESS:
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Update Key change request -> Response status RESP_STATUS_SUCCESS\n")
			% equipmentAddress;
		break;
	case DNPCHNL_RESP_STATUS_INTERMEDIATE:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_INTERMEDIATE\n")
			% equipmentAddress;
		break;
	case DNPCHNL_RESP_STATUS_TIMEOUT:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_TIMEOUT\n")
			% equipmentAddress;
		break;
	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Update Key change request -> Response status DNPCHNL_RESP_STATUS_FAILURE\n")
			% equipmentAddress;
		break;
	}
}

void SecureAuthentification::unsolCallback(void* param, MDNPSESN_UNSOL_RESP_INFO* response)
{
	TMWTARG_UNUSED_PARAM(param);
	TMWTARG_UNUSED_PARAM(response);
}

int SecureAuthentification::passwordCallback(char* buf, int bufsiz, int verify,
	PW_CB_DATA* cb_data)
{
	const char* password = TMWDEFS_NULL;
	TMWTARG_UNUSED_PARAM(verify);
	if (cb_data->password != TMWDEFS_NULL)
	{
		size_t len;
		password = (char*)cb_data->password;
		len = strlen(password);
		if ((int)len > bufsiz)
			len = bufsiz;
		memcpy(buf, password, len);
		return (int)len;
	}
	return 0;
}

void SecureAuthentification::symmetricUpdateKey(SessionStruct& sessionStruct, const std::string& equipmentAddress)
{
	try
	{
		TMWTYPES_UCHAR plainTextArray[2048];
		TMWTYPES_UCHAR operation;
		bool sendUpdateKey = true;
		if (sessionStruct.firstKeyUpdate)
		{
			operation = DNPAUTH_USER_STATUS_ADD;
			sessionStruct.firstKeyUpdate = false;
		}
		else
			operation = DNPAUTH_USER_STATUS_CHANGE;

		plainTextArray[0] = operation & 0xff;

		if (sessionStruct.statusChangeSequenceNumber >= ULONG_MAX)
			sessionStruct.statusChangeSequenceNumber = 0;

		TMWTYPES_ULONG sequence = ++sessionStruct.statusChangeSequenceNumber;
		plainTextArray[1] = sequence & 0xff;
		plainTextArray[2] = (sequence >> 8) & 0xff;
		plainTextArray[3] = (sequence >> 16) & 0xff;
		plainTextArray[4] = (sequence >> 24) & 0xff;

		TMWTYPES_USHORT plainTextLength = 5;
		// DNPAUTH_USER_ROLE_SINGLEUSER : To be used when there is only a single user that requires all permissions
		
		auto it = m_mapOfRole.find(sessionStruct.saInfo.userRole);
		if (it == m_mapOfRole.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): get user role Failed\n") % equipmentAddress;
			return;
		}
		
		TMWTYPES_USHORT userRole = it->second;
		plainTextArray[plainTextLength++] = userRole & 0xff;
		plainTextArray[plainTextLength++] = (userRole >> 8) & 0xff;

		TMWTYPES_USHORT userRoleExpiryInterval = 100;
		plainTextArray[plainTextLength++] = userRoleExpiryInterval & 0xff;
		plainTextArray[plainTextLength++] = (userRoleExpiryInterval >> 8) & 0xff;

		TMWTYPES_USHORT userNameLength = (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.userName.c_str());
		plainTextArray[plainTextLength++] = userNameLength & 0xff;
		plainTextArray[plainTextLength++] = (userNameLength >> 8) & 0xff;

		// For symmetric methods the user name is next
		memcpy(&plainTextArray[plainTextLength], sessionStruct.saInfo.userName.c_str(), userNameLength);
		plainTextLength += userNameLength;

		// Authority Certification Key when Symmetric Key Update is supported
		// The Authority Certification Key will be used to generate the MAC for this data.
		TMWCRYPTO_KEY certKey;
		tmwcrypto_getKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_AUTH_CERT_SYM_KEY, (void*)sessionStruct.saInfo.userNumber, &certKey);

		auto im = m_mapOfMethod.find(sessionStruct.saInfo.saKeyChangeMethod);
		if (im == m_mapOfMethod.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): get Sym Method Failed\n") % equipmentAddress;
			return;
		}

		TMWTYPES_UCHAR method = im->second;

		TMWTYPES_UCHAR certData[2048];
		TMWTYPES_USHORT certDataLength = 0;
		if (!tmwcrypto_MACValue(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, dnpauth_methodToTMWMacAlgo(method), &certKey, 32,
			plainTextArray, plainTextLength, certData, &certDataLength))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Failed to get Authority Cert Key\n") % equipmentAddress;
			return;
		}

		TMWCRYPTO_KEY key;		
		tmwcrypto_generateNewKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_USER_UPDATE_KEY, 
			dnpauth_getUpdateKeyLength(method),
			&key);

		// Add the User Update Key and Certification data to the database
		sessionStruct.pUserNameDbHandle = mdnpsim_authConfigUser(((MDNPSESN*)(sessionStruct.SArequest.pSession))->pDbHandle, (TMWTYPES_CHAR*)sessionStruct.saInfo.userName.c_str(), userNameLength,
			sequence, method, operation, userRole, userRoleExpiryInterval, key.value, key.length, certData, certDataLength);

		// Call mdnpbrm_authUserUpdateKeyChange function to create or update an existing user on the outstation
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Send update Key change request{SequenceNumber-%lu}\n") % equipmentAddress % sessionStruct.statusChangeSequenceNumber;
		if (mdnpbrm_authUserUpdateKeyChange(&sessionStruct.SArequest, sessionStruct.pUserNameDbHandle, sendUpdateKey) == TMWDEFS_NULL)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Send update Key change request{SequenceNumber-%lu} Failed\n") % equipmentAddress % sessionStruct.statusChangeSequenceNumber;
			return;
		}
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Exception in symmetric update Key change\n%s")
			% equipmentAddress
			% e.what();
		return;
	}
}

void SecureAuthentification::asymmetricUpdateKey(SessionStruct& sessionStruct, const std::string& equipmentAddress)
{
	try
	{
		TMWTYPES_UCHAR plainTextArray[2048];
		TMWTYPES_UCHAR operation;
		bool sendUpdateKey = true;
		if (sessionStruct.firstKeyUpdate)
		{
			operation = DNPAUTH_USER_STATUS_ADD;
			sessionStruct.firstKeyUpdate = false;
		}
		else
			operation = DNPAUTH_USER_STATUS_CHANGE;

		plainTextArray[0] = operation & 0xff;

		if (sessionStruct.statusChangeSequenceNumber >= ULONG_MAX)
			sessionStruct.statusChangeSequenceNumber = 0;

		TMWTYPES_ULONG sequence = ++sessionStruct.statusChangeSequenceNumber;
		plainTextArray[1] = sequence & 0xff;
		plainTextArray[2] = (sequence >> 8) & 0xff;
		plainTextArray[3] = (sequence >> 16) & 0xff;
		plainTextArray[4] = (sequence >> 24) & 0xff;

		TMWTYPES_USHORT plainTextLength = 5;
		// DNPAUTH_USER_ROLE_SINGLEUSER : To be used when there is only a single user that requires all permissions
		auto it = m_mapOfRole.find(sessionStruct.saInfo.userRole);
		if (it == m_mapOfRole.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): get user role Failed\n") % equipmentAddress;
			return;
		}

		TMWTYPES_USHORT userRole = it->second;
		plainTextArray[plainTextLength++] = userRole & 0xff;
		plainTextArray[plainTextLength++] = (userRole >> 8) & 0xff;

		TMWTYPES_USHORT userRoleExpiryInterval = 100;
		plainTextArray[plainTextLength++] = userRoleExpiryInterval & 0xff;
		plainTextArray[plainTextLength++] = (userRoleExpiryInterval >> 8) & 0xff;

		TMWTYPES_USHORT userNameLength = (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.userName.c_str());
		plainTextArray[plainTextLength++] = userNameLength & 0xff;
		plainTextArray[plainTextLength++] = (userNameLength >> 8) & 0xff;

		auto im = m_mapOfMethod.find(sessionStruct.saInfo.saKeyChangeMethod);
		if (im == m_mapOfMethod.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): get Asym Method Failed\n") % equipmentAddress;
			return;
		}

		TMWTYPES_UCHAR method = im->second;
		if (!tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_AUTH_ASYM_PRV_KEY, 0, (TMWTYPES_UCHAR*)sessionStruct.saInfo.saAuthPrivateKey.c_str(),
			(TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saAuthPrivateKey.c_str()), (TMWTYPES_UCHAR*)sessionStruct.saInfo.saAuthPrivateKeyPassword.c_str(), (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saAuthPrivateKeyPassword.c_str())))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Failed to add key\n") % equipmentAddress;
			return;
		}

		sessionStruct.pUserNameDbHandle = mdnpsim_authConfigUser(((MDNPSESN*)(sessionStruct.SArequest.pSession))->pDbHandle, (TMWTYPES_CHAR*)sessionStruct.saInfo.userName.c_str(), userNameLength,
			sequence, method, operation, userRole, userRoleExpiryInterval, (TMWTYPES_UCHAR*)"No Update Key Yet", 1, (TMWTYPES_UCHAR*)"No Certification Data Yet", 1);

		tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_USER_ASYM_PUB_KEY, sessionStruct.saInfo.userNumber, (TMWTYPES_UCHAR*)sessionStruct.saInfo.saUserPublicKey.c_str(),
			(TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saUserPublicKey.c_str()), TMWDEFS_NULL, 0);

		tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_USER_ASYM_PRV_KEY, sessionStruct.saInfo.userNumber, (TMWTYPES_UCHAR*)sessionStruct.saInfo.saUserPrivateKey.c_str(),
			(TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saUserPrivateKey.c_str()), (TMWTYPES_UCHAR*)sessionStruct.saInfo.saUserPrivateKeyPassword.c_str(), (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saUserPrivateKeyPassword.c_str()));

		// Get user public key from key file.
		TMWCRYPTO_KEY userPubKey;
		if (tmwcrypto_getKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_USER_ASYM_PUB_KEY, (void*)sessionStruct.saInfo.userNumber, &userPubKey))
		{
			// get index and leave 2 bytes for length of pub key data
			TMWTYPES_USHORT lengthIndex = plainTextLength;
			plainTextLength += 2;

			// User name now
			memcpy(&plainTextArray[plainTextLength], sessionStruct.saInfo.userName.c_str(), userNameLength);
			plainTextLength += userNameLength;

			// Indicate how much room there is left in buffer before calling getKeyData
			TMWTYPES_USHORT userPublicKeyLength = 2048 - plainTextLength;
			if (!getKeyData(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, &userPubKey, (void*)sessionStruct.saInfo.userNumber,
				&plainTextArray[plainTextLength], &userPublicKeyLength))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): get user public key data Failed\n") % equipmentAddress;
				return;
			}
			plainTextLength += userPublicKeyLength;

			plainTextArray[lengthIndex++] = userPublicKeyLength & 0xff;
			plainTextArray[lengthIndex] = (userPublicKeyLength >> 8) & 0xff;
		}

		// Sign this with authority private key.
		TMWCRYPTO_KEY authPrvKey;
		tmwcrypto_getKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_AUTH_ASYM_PRV_KEY, 0, &authPrvKey);
		memcpy(authPrvKey.password, sessionStruct.saInfo.saAuthPrivateKeyPassword.c_str(), strlen(sessionStruct.saInfo.saAuthPrivateKeyPassword.c_str()));
		authPrvKey.passwordLength = (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saAuthPrivateKeyPassword.c_str());

		TMWTYPES_UCHAR certData[2048];
		TMWTYPES_USHORT certDataLength = 0;
		if (!genDigitalSignature(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, dnpauth_methodToSignatureAlgorithm(method), &authPrvKey, plainTextArray, plainTextLength,
			certData, &certDataLength))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Generate Digital Signature Failed\n") % equipmentAddress;
			return;
		}

		TMWCRYPTO_KEY key;
		tmwcrypto_generateNewKey(((MDNPSESN*)(sessionStruct.SArequest.pSession))->dnp.pCryptoHandle, TMWCRYPTO_USER_UPDATE_KEY, 
			dnpauth_getUpdateKeyLength(method),
			&key);

		// Add the User Update Key and Certification data to the database
		sessionStruct.pUserNameDbHandle = mdnpsim_authConfigUser(((MDNPSESN*)(sessionStruct.SArequest.pSession))->pDbHandle, (TMWTYPES_CHAR*)&sessionStruct.saInfo.userName, userNameLength,
			sequence, method, operation, userRole, userRoleExpiryInterval, key.value, key.length, certData, certDataLength);

		// Call mdnpbrm_authUserUpdateKeyChange function to create or update an existing user on the outstation
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Send update Key change request{SequenceNumber-%lu}\n") % equipmentAddress % sessionStruct.statusChangeSequenceNumber;
		if (mdnpbrm_authUserUpdateKeyChange(&sessionStruct.SArequest, sessionStruct.pUserNameDbHandle, sendUpdateKey) == TMWDEFS_NULL)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Send update Key change request{SequenceNumber-%lu} Failed\n") % equipmentAddress % sessionStruct.statusChangeSequenceNumber;
			return;
		}
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Exception in asymmetric update Key change\n%s")
			% equipmentAddress
			% e.what();
		return;
	}
}

bool SecureAuthentification::addAuthUser(SessionStruct& sessionStruct, TMWTYPES_BOOL operateInV2Mode, const std::string& equipmentAddress)
{
#if MDNPCNFG_SUPPORT_SA_VERSION2 && TMWCNFG_SUPPORT_CRYPTO
	if (operateInV2Mode)
	{
		// Store User Update Key in the simulated crypto database.
		// User Update Key,
		// it may be changed remotely using either symmetric or asymmetric cryptography.
		TMWTYPES_UCHAR userKey[16]{};
		if (sessionStruct.saInfo.saUserUpdateKey.empty()) return false;
		if (!decodeKeyString(sessionStruct.userUpdateKey, equipmentAddress, userKey)) return false;
		if (!tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.session))->dnp.pCryptoHandle, TMWCRYPTO_USER_UPDATE_KEY, sessionStruct.userNumber, (TMWTYPES_UCHAR*)&userKey, 16, TMWDEFS_NULL, 0))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nFailed to add default user update key for equipement %s\n") % equipmentAddress;
			return false;
		}

		return true;
	}
#endif 
	// Support DNP Secure Authentication Specification Version 5
#if MDNPCNFG_SUPPORT_SA_VERSION5
	if (!operateInV2Mode)
	{
		if (!sessionStruct.saInfo.noUserAtStartup)
		{
			// Store User Update Key in the simulated crypto database.
			// User Update Key (each DNP3 user requires their own Update Key),
			// it may be changed remotely using either symmetric or asymmetric cryptography.
			// 16 octes for AES128 key, and 32 octes for AES256.
			TMWTYPES_UCHAR userKey[16]{};
			if (sessionStruct.saInfo.saUserUpdateKey.empty()) return false;
			if (!decodeKeyString(sessionStruct.saInfo.saUserUpdateKey, equipmentAddress, userKey)) return false;
			if (!tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.session))->dnp.pCryptoHandle, TMWCRYPTO_USER_UPDATE_KEY, sessionStruct.saInfo.userNumber, (TMWTYPES_UCHAR*)&userKey, 16, TMWDEFS_NULL, 0))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nFailed to add default user update key for equipement %s\n") % equipmentAddress;
				return false;
			}

			if (!mdnpsesn_addAuthUser(sessionStruct.session, sessionStruct.saInfo.userNumber))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nFailed to add auth user(number %d) for equipement %s\n") % sessionStruct.saInfo.userNumber % equipmentAddress;
				return false;
			}
		}

		if (sessionStruct.saInfo.updateKeyChangeSym)
		{
			// Store Authority Certification Key in the simulated crypto database.
			// Authority Certification Key : needs to be set both in the master and in the outstation.
			TMWTYPES_UCHAR authoritySymCertKey[32]{};
			if (sessionStruct.saInfo.saCertAuthority.empty()) return false;
			if (!decodeKeyString(sessionStruct.saInfo.saCertAuthority, equipmentAddress, authoritySymCertKey)) return false;
			if (!tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.session))->dnp.pCryptoHandle, TMWCRYPTO_AUTH_CERT_SYM_KEY, sessionStruct.saInfo.userNumber, (TMWTYPES_UCHAR*)&authoritySymCertKey, 32, TMWDEFS_NULL, 0))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nFailed to add authority sym cert for equipement %s\n") % equipmentAddress;
				return false;
			}
		}

		if (!sessionStruct.saInfo.updateKeyChangeSym)
		{
			// Store Outstation Public Key in the simulated crypto database when Asymmetric Key Update is supported.
			// Outstation Public Key
			if (sessionStruct.saInfo.saOutPublicKey.empty())
				return false;

			const TMWTYPES_CHAR* pPublicKey = sessionStruct.saInfo.saOutPublicKey.c_str();
			TMWTYPES_USHORT publickeyLength = (TMWTYPES_USHORT)strlen(sessionStruct.saInfo.saOutPublicKey.c_str());
			if (!tmwcrypto_configSimKey(((MDNPSESN*)(sessionStruct.session))->dnp.pCryptoHandle, TMWCRYPTO_OS_ASYM_PUB_KEY, sessionStruct.saInfo.userNumber, (TMWTYPES_UCHAR*)pPublicKey, publickeyLength, TMWDEFS_NULL, 0))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nFailed to add public key for equipement %s\n") % equipmentAddress;
				return false;
			}
		}

		return true;
	}
#endif
	return false;
}

bool SecureAuthentification::genDigitalSignature(
	void* pCryptoHandle,
	TMWTYPES_ULONG       algorithm,
	TMWCRYPTO_KEY* pKey,
	TMWTYPES_UCHAR* pData,
	TMWTYPES_USHORT      dataLength,
	TMWTYPES_UCHAR* pSignatureData,
	TMWTYPES_USHORT* pSignatureLength)
{
#if TMWCNFG_USE_OPENSSL
	int              keyType;
	int              keySizeInBits;
	int              requiredSize;
	char* pRequiredType;
	TMWTYPES_BOOL    error;
	unsigned int     length;
	int              retCode;
	EVP_PKEY* pEVPKey;
#if defined(OPENSSL_VERSION_NUMBER) && (OPENSSL_VERSION_NUMBER < 0x1010000fL)
	EVP_MD_CTX       md_ctx;
#endif
	EVP_MD_CTX* pEVPmdCtx;
	PW_CB_DATA       passworddata;
	TMWTARG_UNUSED_PARAM(pCryptoHandle);

	/* Read private key */
	BIO* pBio = BIO_new(BIO_s_file());
	BIO_read_filename(pBio, (char*)pKey->value);
	if (pBio == NULL)
	{
		/* errno contains error  */
#if TMWCNFG_SUPPORT_DIAG
		TMWDIAG_ERROR((boost::format("tmwcrypto: genDigitalSignature, could not open key file, %1% ")
			% (char*)pKey->value).str().c_str());
#endif
		return TMWDEFS_FALSE;
	}

#if defined(OPENSSL_VERSION_NUMBER) && (OPENSSL_VERSION_NUMBER < 0x1010000fL)
	pEVPmdCtx = &md_ctx;
#else
	pEVPmdCtx = EVP_MD_CTX_new();
#endif
	if (pKey->passwordLength != 0)
	{
		pKey->password[pKey->passwordLength] = '\0';
		passworddata.password = pKey->password;
	}
	else
	{
		passworddata.password = TMWDEFS_NULL;
	}

	/* If the key is an RSA key it will use RSA, if DSA key it will use DSA */
	pEVPKey = PEM_read_bio_PrivateKey(pBio, NULL, (pem_password_cb*)passwordCallback, &passworddata);

	BIO_free(pBio);

	if (pEVPKey == TMWDEFS_NULL)
	{
		TMWDIAG_ERROR("tmwcrypto: genDigitalSignature, could not read private key, is it password protected?");
		return TMWDEFS_FALSE;
	}

	/* Check that the correct type and size key is being used. */
	requiredSize = 0;
	pRequiredType = "";
	error = TMWDEFS_FALSE;
	/* Get the size in bits*/
	keySizeInBits = EVP_PKEY_bits(pEVPKey);

	/* Get the type */
	keyType = EVP_PKEY_id(pEVPKey);

	if ((algorithm == TMWCRYPTO_ALG_SIGN_DSA_1024_SHA1)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_DSA_2048_SHA256)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_DSA_3072_SHA256))
	{
		if (keyType != EVP_PKEY_DSA)
		{
			pRequiredType = "DSA";
			error = TMWDEFS_TRUE;
		}
	}
	else if ((algorithm == TMWCRYPTO_ALG_SIGN_RSA_2048_SHA256)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_1024_SHA1)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_3072_SHA256))
	{
		if (keyType != EVP_PKEY_RSA)
		{
			pRequiredType = "RSA";
			error = TMWDEFS_TRUE;
		}
	}
	else
	{
		return TMWDEFS_FALSE;
	}

	if (error)
	{
#if TMWCNFG_SUPPORT_DIAG
		TMWDIAG_ERROR((boost::format("tmwcrypto: genDigitalSignature, key %1% is wrong type expected %2%")
			% (char*)pKey->value % pRequiredType).str().c_str());
#endif
		return TMWDEFS_FALSE;
	}

	if ((algorithm == TMWCRYPTO_ALG_SIGN_DSA_1024_SHA1)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_1024_SHA1))
	{
		if (keySizeInBits != 1024)
		{
			requiredSize = 1024;
			error = TMWDEFS_TRUE;
		}
	}
	else if ((algorithm == TMWCRYPTO_ALG_SIGN_DSA_2048_SHA256)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_2048_SHA256))
	{
		if (keySizeInBits != 2048)
		{
			requiredSize = 2048;
			error = TMWDEFS_TRUE;
		}
	}
	else if ((algorithm == TMWCRYPTO_ALG_SIGN_DSA_3072_SHA256)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_3072_SHA256))
	{
		if (keySizeInBits != 3072)
		{
			requiredSize = 3072;
			error = TMWDEFS_TRUE;
		}
	}
	else
	{
		return TMWDEFS_FALSE;
	}

	if (error)
	{
#if TMWCNFG_SUPPORT_DIAG
		TMWDIAG_ERROR((boost::format("tmwcrypto: genDigitalSignature, key %1% is wrong size, expected %2% bits")
			% (char*)pKey->value % requiredSize).str().c_str());
#endif
		return TMWDEFS_FALSE;
	}

	/* Do the signature */
	if ((algorithm == TMWCRYPTO_ALG_SIGN_DSA_1024_SHA1)
		|| (algorithm == TMWCRYPTO_ALG_SIGN_RSA_1024_SHA1))
	{
		EVP_SignInit(pEVPmdCtx, EVP_sha1());
	}
	else
	{
		EVP_SignInit(pEVPmdCtx, EVP_sha256());
	}

	EVP_SignUpdate(pEVPmdCtx, pData, dataLength);

	retCode = EVP_SignFinal(pEVPmdCtx, pSignatureData, &length, pEVPKey);

	*pSignatureLength = (TMWTYPES_USHORT)length;

#if defined(OPENSSL_VERSION_NUMBER) && (OPENSSL_VERSION_NUMBER < 0x1010000fL)
	EVP_MD_CTX_cleanup(&md_ctx);
#else 
	EVP_MD_CTX_free(pEVPmdCtx);
#endif
	EVP_PKEY_free(pEVPKey);

	if (retCode == 1)
		return TMWDEFS_TRUE;
	else
		return TMWDEFS_FALSE;

#else
	/* Put target code here */
	TMWTARG_UNUSED_PARAM(pCryptoHandle);
	TMWTARG_UNUSED_PARAM(algorithm);
	TMWTARG_UNUSED_PARAM(pKey);
	TMWTARG_UNUSED_PARAM(pData);
	TMWTARG_UNUSED_PARAM(dataLength);
	TMWTARG_UNUSED_PARAM(pSignatureData);
	TMWTARG_UNUSED_PARAM(pSignatureLength);
	return(TMWDEFS_FALSE);
#endif
}

bool SecureAuthentification::getKeyData( void* pCryptoHandle, TMWCRYPTO_KEY* pKey,
	void* pKeyHandle, TMWTYPES_UCHAR* pKeyData, TMWTYPES_USHORT* pKeyLength)
{
#if TMWCNFG_USE_OPENSSL
	TMWTARG_UNUSED_PARAM(pCryptoHandle);

#if TMWCNFG_SUPPORT_CRYPTO_ASYM
	if (pKey->keyType == TMWCRYPTO_USER_ASYM_PUB_KEY)
	{
		/*  From Jan 6 2011 DNP3 Tech SA Teleconference TC11-01-06-SA Minutes.
		 *  The public key should be an octet by octet copy of the
		 *  SubjectPublicKeyInfo field from the X509 certificate (RFC 5280).
		 */
		EVP_PKEY* pEVPKey;
		int            len;
		unsigned char* pp;
		PW_CB_DATA     passworddata;

		BIO* pBio = BIO_new(BIO_s_file());
		BIO_read_filename(pBio, (char*)pKey->value);
		if (pBio == NULL)
		{
#if TMWCNFG_SUPPORT_DIAG
			TMWDIAG_ERROR((boost::format("tmwcrypto: getKeyData, could not open key file, %1%")
				% (char*)pKey->value).str().c_str());
#endif
			return TMWDEFS_FALSE;
		}

		if (pKey->passwordLength != 0)
		{
			pKey->password[pKey->passwordLength] = '\0';
			passworddata.password = pKey->password;
		}
		else
		{
			passworddata.password = TMWDEFS_NULL;
		}

		pEVPKey = PEM_read_bio_PUBKEY(pBio, NULL, (pem_password_cb*)passwordCallback, &passworddata);
		if (pEVPKey != NULL)
		{
			BIO_free(pBio);
		}

		/* This will allocate pp,
		 * I think I could point pp at my memory also.
		 */
		pp = NULL;
		len = i2d_PUBKEY(pEVPKey, &pp);

		EVP_PKEY_free(pEVPKey);

		/* Make sure there is enough room for the key data */
		if (len <= *pKeyLength)
		{
			memcpy(pKeyData, pp, len);
			*pKeyLength = (TMWTYPES_USHORT)len;
			return TMWDEFS_TRUE;
		}
		return TMWDEFS_FALSE;
	}
#endif
#endif 

#if TMWCNFG_USE_MANAGED_SCL
	/* If TMW managed implementation (TH and .NET) is being used and
	 * it was not a TMWCRYPTO_USER_ASYM_PUB_KEY handled by OpenSSL above
	 */
	return TMWCryptoWrapper_getKeyData(pCryptoHandle, pKey, pKeyHandle, pKeyData, pKeyLength);

#elif TMWCNFG_USE_SIMULATED_CRYPTO_DB
	TMWTARG_UNUSED_PARAM(pKeyHandle);
	TMWTARG_UNUSED_PARAM(pCryptoHandle);

	/* Just copy the contents of the key value field into keydata */
	if (pKey->length <= *pKeyLength)
	{
		memcpy(pKeyData, pKey->value, pKey->length);
		*pKeyLength = pKey->length;
		return TMWDEFS_TRUE;
	}
	return TMWDEFS_FALSE;

#elif TMWCNFG_USE_GATEWAY_DB
	if (s_getKeyDataFunc)
		return s_getKeyDataFunc(pCryptoHandle, pKey, pKeyHandle, pKeyData, pKeyLength);
	return TMWDEFS_FALSE;
#else
	/* Put target code here */
	TMWTARG_UNUSED_PARAM(pCryptoHandle);
	TMWTARG_UNUSED_PARAM(pKey);
	TMWTARG_UNUSED_PARAM(pKeyData);
	TMWTARG_UNUSED_PARAM(pKeyLength);
	TMWTARG_UNUSED_PARAM(pKeyHandle);
	return TMWDEFS_FALSE;
#endif
}

void SecureAuthentification::sendUpdateKey(SessionStruct& sessionStruct)
{
	sessionStruct.SArequest.pUserCallbackParam = TMWDEFS_NULL;
	sessionStruct.SArequest.pUserCallback = TMWDEFS_NULL;

	if (sessionStruct.pUserNameDbHandle != nullptr) 
		mdnpbrm_authUserSendSymUpdateKey(&sessionStruct.SArequest, sessionStruct.pUserNameDbHandle);
}
}}
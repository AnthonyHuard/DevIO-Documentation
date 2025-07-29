#ifndef SCRAMBLE_HPP
#define SCRAMBLE_HPP

#include "DevIOKit.h"

#ifdef __cplusplus

//#include "crypto\envcrypto.hpp"
#include <string>

namespace DevIO { namespace kit {

std::string DEVIO_KIT scrambleText(const std::string & text);
std::string DEVIO_KIT unscrambleText(const std::string & text);

std::string DEVIO_KIT EncodeHexa(const std::string & str);
std::string DEVIO_KIT DecodeHexa(const std::string & str);
} }

extern "C" {
#endif
	//void DEVIO_KIT DevIOKitScrambleText(const char* input, char *output, size_t len);
	//void DEVIO_KIT DevIOKitUnscrambleText(const char* input, char *output, size_t len);
	USHORT DEVIO_KIT DevIOKitScrambleText64(const char* input, char *output, size_t len);
	USHORT DEVIO_KIT DevIOKitUnscrambleText64(const char* input, char *output, size_t len);
#ifdef __cplusplus
}
#endif

#endif // SCRAMBLE_HPP

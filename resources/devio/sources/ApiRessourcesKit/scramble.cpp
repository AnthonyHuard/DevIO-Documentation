#pragma warning( disable : 4251 4786 4275 )

#define NOMINMAX
#define _DEVIO_KIT_

#include "DevIOKitScrambleText.h"
#include "DevIOKitBase64.h"
#include "rijndael.h"
#include <memory>
#include <algorithm>
#include <iomanip>

#define TECH_SCRAMBLE_KEY "ZLPDFTGIHYHDLVKJ"

namespace DevIO { namespace kit {

std::string scrambleText(const std::string & text)
   {
//   TECH_TRCDUMP_FUNC( "scrambleText_DF", "scrambleText" );

   std::auto_ptr<char> scrambledText( new char[text.size() + 16] );

   Rijndael rijndael;
   rijndael.init(Rijndael::CBC,
      Rijndael::Encrypt,
      reinterpret_cast<const UINT8 *>(TECH_SCRAMBLE_KEY),
      Rijndael::Key16Bytes);

   int scrambledTextSize = rijndael.padEncrypt(
      reinterpret_cast<const UINT8 *>(text.data()),
      text.size(),
      reinterpret_cast<UINT8 *>(scrambledText.get()) );

//   TECH_TRCDUMP_DUMP( "scrambleText_TRC", scrambledText.get(), scrambledTextSize );

   return std::string(scrambledText.get(), scrambledTextSize);
   }

std::string unscrambleText(const std::string & text)
   {
//   TECH_TRCDUMP_FUNC( "unscrambleText_DF", "unscrambleText" );

//   TECH_TRCDUMP_DUMP( "unscrambleText_TRC", text.data(), text.size() );

   std::auto_ptr<char> clearText( new char[text.size()] );

   Rijndael rijndael;
   rijndael.init(
      Rijndael::CBC,
      Rijndael::Decrypt,
      reinterpret_cast<const UINT8 *>(TECH_SCRAMBLE_KEY),
      Rijndael::Key16Bytes);

   int clearTextSize = rijndael.padDecrypt(
      reinterpret_cast<const UINT8 *>(text.data()),
      text.size(),
      reinterpret_cast<UINT8 *>(clearText.get()) );

   return std::string(clearText.get(), clearTextSize);
   }

std::string DEVIO_KIT EncodeHexa(const std::string & str)
{
   std::ostringstream stream;
   stream << std::hex << std::setfill('0') << std::uppercase;

   size_t nb = str.size();
   for ( size_t i = 0; i < nb; i++ )
      {
      stream << std::setw(2) << static_cast<unsigned int>( static_cast<unsigned char>(str[i]) );
      }

   return stream.str();
}

std::string DEVIO_KIT DecodeHexa(const std::string & str)
{
	std::string ret;
	size_t nb = str.length();
	char c = 0;
	for ( size_t i = 0; i < nb; i++ )
	{
		const char & h = str[i];
		c <<= 4;

		if ( h >= '0' && h <= '9' ) c |= ( h - '0' );
		else if ( h >='A' && h <= 'F' ) c |= ( h + 10 - 'A' );
		else if ( h >='a' && h <= 'f' ) c |= ( h + 10 - 'a' );
		else return "";

		if ( ( i & 1 ) == 1 )
		{
			ret.append( 1, c );
			c = 0;
		}
	}
	return ret;
}


} }

void DevIOKitScrambleText(const char* input, char *output, size_t len)
{
	std::string result = DevIO::kit::scrambleText(input);
	strncpy(output, DevIO::kit::EncodeHexa(result).c_str(), len);
}

USHORT DevIOKitScrambleText64(const char* input, char *output, size_t len)
{
	std::string result = DevIO::kit::scrambleText(input);
	std::string base64;
	try {
		DevIO::kit::Base64Mime::encode(result.begin(), result.end(), std::inserter( base64, base64.end() ), DevIO::kit::Base64Mime::InfiniteLineSize, "");
		strncpy(output, base64.c_str(), len);
	}
	catch (ServNT::Error&)
	{
		return DEVIO_NO_OK;
	}
	return DEVIO_OK;
}

void DevIOKitUnscrambleText(const char* input, char *output, size_t len)
{
	std::string result = DevIO::kit::unscrambleText(DevIO::kit::DecodeHexa(input));
	strncpy(output, result.c_str(), len);
}

USHORT DevIOKitUnscrambleText64(const char* input, char *output, size_t len)
{
	std::string clearText;
	std::string instr(input);
	try {
		DevIO::kit::Base64Mime::decode(instr.begin(), instr.end(), std::inserter( clearText, clearText.end() ));
		std::string result = DevIO::kit::unscrambleText(clearText);
		strncpy(output, result.c_str(), len);
	}
	catch (ServNT::Error&)
	{
		return DEVIO_NO_OK;
	}
	return DEVIO_OK;
}

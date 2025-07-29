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

#ifndef Modem_h
#define Modem_h

#include "ServError.h"
#include "Lexer.h"
#include <windows.h>
#include <string>
#include <map>

namespace ServNT { namespace Registry {
	class Key;
} }


namespace DevIO { namespace ICModem {

	class Modem
	{
		public:
			typedef std::map<std::string, std::string> Commands;

			class NotFoundError : public ServNT::ErrorMessage<NotFoundError> {};
			class BadBinarySizeError : public ServNT::ErrorMessage<BadBinarySizeError> {};
			class BadCommandFormatError : public ServNT::ErrorMessage<BadCommandFormatError> {};

			#define FOR_EACH_MODEM_RESPONSE_STATE( doMacro ) \
				doMacro( Ok,					0x00 ) \
				doMacro( NegotiationProgress,	0x01 ) \
				doMacro( Connect,				0x02 ) \
				doMacro( Error,					0x03 ) \
				doMacro( NoCarrier,				0x04 ) \
				doMacro( NoDialtone,			0x05 ) \
				doMacro( Busy,					0x06 ) \
				doMacro( NoAnswer,				0x07 ) \
				doMacro( Ring,					0x08 ) \
				doMacro( RingDuration,			0x91 ) \
				doMacro( RingBreak,				0x92 ) \
				doMacro( Date,					0x93 ) \
				doMacro( Time,					0x94 ) \
				doMacro( Number,				0x95 ) \
				doMacro( Name,					0x96 ) \
				doMacro( Message,				0x97 ) \
				doMacro( SingleRing,			0x98 ) \
				doMacro( DoubleRing,			0x99 ) \
				doMacro( TripleRing,			0x9A ) \
				doMacro( Blocked,				0x1C ) \
				doMacro( Delayed,				0x1D ) \
				doMacro( SmsError,				0x100 ) \
				doMacro( SmsReceived,			0x101 ) \
				doMacro( SmsListItem,			0x102 ) \
				doMacro( GsmNumber,				0x200 ) \
				doMacro( GsmError,				0x201 ) \
				doMacro( IsdnNumber,			0x300 ) \
				doMacro( SyntaxError,			0xFFFD ) \
				doMacro( Disconnected,			0xFFFE ) \
				doMacro( Unplugged,				0xFFFF ) \

			#define DECLARE_MODEM_RESPONSE_STATE( name, value ) name = value,
			enum ResponseState
			{
				FOR_EACH_MODEM_RESPONSE_STATE( DECLARE_MODEM_RESPONSE_STATE )
			};
			#undef DECLARE_MODEM_RESPONSE_STATE

			#pragma pack( push, 1 )
			struct ModemProp
			{
				DWORD dialOptions;
				DWORD callSetupFailTimeout;
				DWORD inactivityTimeout;
				DWORD speakerVolume;
				DWORD speakerMode;
				DWORD modemOptions;
				DWORD maxDteRate;
				DWORD maxDceRate;
			};
			#pragma pack( pop )

			static Modem findModemAttachedTo(const char * comPortName);

			Modem() {}

			const std::string & friendlyName() const { return m_friendlyName; }
			const std::string & resetCommand() const { return m_resetCommand; }
			const Commands & initCommands() const { return m_initCommands; }
			const Commands & hangUpCommands() const { return m_hangUpCommands; }
			const Commands & answerCommands() const { return m_answerCommands; }
			const std::string & commandPrefix() const { return m_commandPrefix; }
			const std::string & dialPrefix() const { return m_dialPrefix; }
			const std::string & dialTone() const { return m_dialTone; }
			const std::string & dialPulse() const { return m_dialPulse; }
			const std::string & dialSuffix() const { return m_dialSuffix; }
			const std::string & commandTerminator() const { return m_commandTerminator; }
			const ModemProp & properties() const { return m_properties; }

			const Commands & enableCallerIDCommands() const { return m_enableCallerIDCommands; }

			bool hasIsdnSupport() const { return m_hasIsdnSupport; }
			const Commands & initIsdnCommands() const { return m_initIsdnCommands; }
			const std::string & isdnNumberFilter() const { return m_isdnNumberFilter; }

			bool hasGsmSupport() const { return m_hasGsmSupport; }
			const Commands & initGsmCommands() const { return m_initGsmCommands; }
			const std::string & gsmNumberFilter() const { return m_gsmNumberFilter; }

			bool hasSmsSupport() const { return m_hasSmsSupport; }
			const Commands & initSmsCommands() const { return m_initSmsCommands; }
			const std::string & getSmsListCommand() const { return m_getSmsListCommand; }
			std::string delSmsCommand(const std::string & smsIndex) const;
			const std::string & smsIndexFilter() const { return m_smsIndexFilter; }

			void resetResponse();
			Lexer::MatchResult parseResponse(char c);
			Lexer::MatchResult bestPartialMatchedResponse(const std::string data);
			Lexer::MatchResult responseResult();
			const std::string & matchedResponseToken() const;
			ResponseState matchedResponseState() const;

			static std::string responseStateAsText(ResponseState responseState);

		private:
			class ResponseLexer : public SimpleLexer
			{
				public:
					typedef boost::shared_ptr<ResponseLexer> Ptr;

					ResponseLexer(const std::string & token, ResponseState responseState);

					ResponseState responseState() const
						{ return m_responseState; }

				private:
					ResponseState m_responseState;
			};

			typedef CompositeLexerOf<ResponseLexer> CompositeResponseLexer;

			Modem(const ServNT::Registry::Key & modemKey);

			void findTapiCommands(const ServNT::Registry::Key & modemKey, bool required);
			void findTapiSettingsCommands(const ServNT::Registry::Key & modemKey, bool required);
			void findTapiProperties(const ServNT::Registry::Key & modemKey, bool required);
			void findDevioConfig(const std::string & model, bool root);
			void findDevioTapiConfig(const ServNT::Registry::Key & devIOModem);
			void findDevioTapiCommands(const ServNT::Registry::Key & tapiKey);
			void findDevioIsdnConfig(const ServNT::Registry::Key & devIOModem);
			void findDevioIsdnCommands(const ServNT::Registry::Key & isdnKey);
			void findDevioGsmConfig(const ServNT::Registry::Key & devIOModem);
			void findDevioGsmCommands(const ServNT::Registry::Key & gsmKey);
			void findDevioSmsConfig(const ServNT::Registry::Key & devIOModem);
			void findDevioSmsCommands(const ServNT::Registry::Key & smsKey);
			void findDevioResponses(const ServNT::Registry::Key & devIOSubKey);
			void findResponses(const ServNT::Registry::Key & responsesKey);
			static void findCommands(Commands & commands, const ServNT::Registry::Key & key, const std::string & name, bool required);
			static void findCommand(std::string & command, const ServNT::Registry::Key & key, const std::string & name, bool required, bool expand = true);
			static std::string expandMacros(const std::string & command);
			static std::string expandMacro(const std::string & command, const char * from, const char * to);
			static std::string expandBinaryMacro(const std::string & command);

			std::string m_model;
			std::string m_friendlyName;

			std::string m_resetCommand;
			Commands m_initCommands;
			Commands m_hangUpCommands;
			Commands m_answerCommands;
			std::string m_commandPrefix;
			std::string m_dialPrefix;
			std::string m_dialTone;
			std::string m_dialPulse;
			std::string m_dialSuffix;
			std::string m_commandTerminator;
			ModemProp m_properties;

			Commands m_enableCallerIDCommands;

			bool m_hasIsdnSupport;
			Commands m_initIsdnCommands;
			std::string m_isdnNumberFilter;

			bool m_hasGsmSupport;
			Commands m_initGsmCommands;
			std::string m_gsmNumberFilter;

			bool m_hasSmsSupport;
			Commands m_initSmsCommands;
			std::string m_getSmsListCommand;
			std::string m_delSmsCommand;
			std::string m_smsIndexFilter;

			CompositeResponseLexer m_compositeResponseLexer;

			static const std::string m_commandPlaceHolder;
	};

} }

#endif // Modem_h

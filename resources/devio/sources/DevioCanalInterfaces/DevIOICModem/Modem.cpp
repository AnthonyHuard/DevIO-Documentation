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

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 )
#endif

#include "Modem.h"
#include "DevIOKitFormat.h"
#include "ServRegistry.h"
#include <boost/regex.hpp>

namespace DevIO { namespace ICModem {


#pragma pack( push, 1 )
struct ResponseData
{
	BYTE responseState;
	BYTE negotiatedOptions;
	DWORD negotiatedDCERate;
	DWORD negotiatedDTERate;
};
#pragma pack( pop )


// class Modem

const std::string Modem::m_commandPlaceHolder = "<#>";

Modem Modem::findModemAttachedTo(const char * comPortName)
{
	ServNT::Registry::Key modemsKey = ServNT::Registry::Key::HKLM
		.openSubKey( "SYSTEM\\CurrentControlSet\\Control\\Class\\{4D36E96D-E325-11CE-BFC1-08002BE10318}", KEY_ENUMERATE_SUB_KEYS );

	const boost::regex keyNameFilter( "[0-9]{4}" );

	for ( ServNT::Registry::KeyIterator keyIterator = modemsKey.beginKey(); keyIterator != modemsKey.endKey(); ++keyIterator )
	{
		const std::string & keyName = *keyIterator;

		if ( !boost::regex_match(keyName, keyNameFilter) ) continue;

		ServNT::Registry::Key modemKey = modemsKey.openSubKey( keyName, KEY_QUERY_VALUE );

		if ( modemKey.queryValueString("AttachedTo") == comPortName )
		{
			return Modem( modemKey );
		}
	}

	throw NotFoundError::create("No modem attached to %s") % comPortName;
}

Modem::Modem(const ServNT::Registry::Key & modemKey)
	: m_hasIsdnSupport( false )
	, m_hasGsmSupport( false )
	, m_hasSmsSupport( false )
{
	m_model = modemKey.queryValueString("Model");
	m_friendlyName = modemKey.queryValueString("FriendlyName");

	findTapiCommands(modemKey, true);

	ServNT::Registry::KeyName responsesKeyBaseName = "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Unimodem\\DeviceSpecific";
	std::string responsesKeyName = modemKey.queryValueString("ResponsesKeyName");
	findResponses( ServNT::Registry::Key::HKLM.openSubKey( responsesKeyBaseName / responsesKeyName / "Responses", KEY_QUERY_VALUE | KEY_WOW64_64KEY ) );

	findDevioConfig(m_model, true);
}

void Modem::findTapiCommands(const ServNT::Registry::Key & modemKey, bool required)
{
	findCommand(m_resetCommand, modemKey, "Reset", required);
	findCommands(m_initCommands, modemKey, "Init", required);
	findCommands(m_hangUpCommands, modemKey, "Hangup", required);
	findCommands(m_answerCommands, modemKey, "Answer", required);
	findTapiSettingsCommands(modemKey, required);
	findTapiProperties(modemKey, required);
	findCommands(m_enableCallerIDCommands, modemKey, "EnableCallerID", false);
}

void Modem::findTapiSettingsCommands(const ServNT::Registry::Key & modemKey, bool required)
{
	ServNT::Registry::Key settingsKey;

	try
	{
		settingsKey = modemKey.openSubKey("Settings", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( required || e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findCommand(m_commandPrefix, settingsKey, "Prefix", required);
	findCommand(m_dialPrefix, settingsKey, "DialPrefix", required);
	findCommand(m_dialTone, settingsKey, "Tone", false);
	findCommand(m_dialPulse, settingsKey, "Pulse", false);
	findCommand(m_dialSuffix, settingsKey, "DialSuffix", false);
	findCommand(m_commandTerminator, settingsKey, "Terminator", required);
}

void Modem::findTapiProperties(const ServNT::Registry::Key & modemKey, bool required)
{
	std::string propertiesValue;

	try
	{
		propertiesValue = modemKey.queryValueString("Properties");
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( required || e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	if ( propertiesValue.size() != sizeof ModemProp )
		throw BadBinarySizeError::create("Error: bad registry value size of Properties in %s") % modemKey.absoluteName();
	m_properties = *reinterpret_cast<const ModemProp *>( propertiesValue.data() );
}

void Modem::findDevioConfig(const std::string & model, bool root)
{
	ServNT::Registry::KeyName devIOModemsKeyName = "SOFTWARE\\TECHNILOG\\DevIOModems";
	ServNT::Registry::Key devIOModem;

	try
	{
		devIOModem = ServNT::Registry::Key::HKLM.openSubKey( devIOModemsKeyName / model, KEY_QUERY_VALUE );
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( !root || e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	bool useActualModel = false;
	std::string actualModel;

	try
	{
		actualModel = devIOModem.queryValueString("use");
		useActualModel = true;
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
	}

	if ( useActualModel )
		findDevioConfig(actualModel, false);

	findDevioTapiConfig(devIOModem);
	findDevioIsdnConfig(devIOModem);
	findDevioGsmConfig(devIOModem);
	findDevioSmsConfig(devIOModem);

	if ( root )
	{
		if ( hasIsdnSupport() )
		{
			if ( m_isdnNumberFilter.empty() )
				throw NotFoundError::create("Error: registry value ISDN\\CallNumberFilter not found");
		}

		if ( hasGsmSupport() )
		{
			if ( m_gsmNumberFilter.empty() )
				throw NotFoundError::create("Error: registry value GSM\\CallNumberFilter not found");
		}

		if ( hasSmsSupport() )
		{
			if ( m_smsIndexFilter.empty() )
				throw NotFoundError::create("Error: registry value SMS\\ItemIndexFilter not found");

			if ( m_getSmsListCommand.empty() )
				throw NotFoundError::create("Error: registry value SMS\\Commands\\GetList not found");

			if ( m_delSmsCommand.empty() )
				throw NotFoundError::create("Error: registry value SMS\\Commands\\DelItem not found");
		}
	}
}

void Modem::findDevioTapiConfig(const ServNT::Registry::Key & devIOModem)
{
	ServNT::Registry::Key tapiKey;

	try
	{
		tapiKey = devIOModem.openSubKey("TAPI", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findDevioTapiCommands(tapiKey);
	findDevioResponses(tapiKey);
}

void Modem::findDevioTapiCommands(const ServNT::Registry::Key & tapiKey)
{
	ServNT::Registry::Key tapiCommandsKey;

	try
	{
		tapiCommandsKey = tapiKey.openSubKey("Commands", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findTapiCommands(tapiCommandsKey, false);
}

void Modem::findDevioIsdnConfig(const ServNT::Registry::Key & devIOModem)
{
	ServNT::Registry::Key isdnKey;

	try
	{
		isdnKey = devIOModem.openSubKey("ISDN", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	m_hasIsdnSupport = true;
	findCommand(m_isdnNumberFilter, isdnKey, "CallNumberFilter", false, false);
	findDevioIsdnCommands(isdnKey);
	findDevioResponses(isdnKey);
}

void Modem::findDevioIsdnCommands(const ServNT::Registry::Key & isdnKey)
{
	ServNT::Registry::Key isdnCommandsKey;

	try
	{
		isdnCommandsKey = isdnKey.openSubKey("Commands", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findCommands(m_initIsdnCommands, isdnCommandsKey, "Init", false);
}

void Modem::findDevioGsmConfig(const ServNT::Registry::Key & devIOModem)
{
	ServNT::Registry::Key gsmKey;

	try
	{
		gsmKey = devIOModem.openSubKey("GSM", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	m_hasGsmSupport = true;
	findCommand(m_gsmNumberFilter, gsmKey, "CallNumberFilter", false, false);
	findDevioGsmCommands(gsmKey);
	findDevioResponses(gsmKey);
}

void Modem::findDevioGsmCommands(const ServNT::Registry::Key & gsmKey)
{
	ServNT::Registry::Key gsmCommandsKey;

	try
	{
		gsmCommandsKey = gsmKey.openSubKey("Commands", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findCommands(m_initGsmCommands, gsmCommandsKey, "Init", false);
}

void Modem::findDevioSmsConfig(const ServNT::Registry::Key & devIOModem)
{
	ServNT::Registry::Key smsKey;

	try
	{
		smsKey = devIOModem.openSubKey("SMS", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	m_hasSmsSupport = true;
	findCommand(m_smsIndexFilter, smsKey, "ItemIndexFilter", false, false);
	findDevioSmsCommands(smsKey);
	findDevioResponses(smsKey);
}

void Modem::findDevioSmsCommands(const ServNT::Registry::Key & smsKey)
{
	ServNT::Registry::Key smsCommandsKey;

	try
	{
		smsCommandsKey = smsKey.openSubKey("Commands", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findCommands(m_initSmsCommands, smsCommandsKey, "Init", false);
	findCommand(m_getSmsListCommand, smsCommandsKey, "GetList", false);

	findCommand(m_delSmsCommand, smsCommandsKey, "DelItem", false);
	if ( !m_delSmsCommand.empty() && m_delSmsCommand.find(m_commandPlaceHolder) == std::string::npos )
		throw BadCommandFormatError::create("Error: missing placeholder %s in command DelItem in %s: %s")
			% m_commandPlaceHolder % smsCommandsKey.absoluteName() % m_delSmsCommand;
}

void Modem::findDevioResponses(const ServNT::Registry::Key & devIOSubKey)
{
	ServNT::Registry::Key responsesKey;

	try
	{
		responsesKey = devIOSubKey.openSubKey("Responses", KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	findResponses(responsesKey);
}

std::string Modem::delSmsCommand(const std::string & smsIndex) const
{
	std::string command = m_delSmsCommand;

	std::string::size_type pos = command.find( m_commandPlaceHolder );
	command.replace( pos, m_commandPlaceHolder.size(), smsIndex );

	return command;
}

void Modem::resetResponse()
{
	m_compositeResponseLexer.reset();
}

Lexer::MatchResult Modem::parseResponse(char c)
{
	return m_compositeResponseLexer.parse(c);
}

Lexer::MatchResult Modem::bestPartialMatchedResponse(const std::string data)
{
	return m_compositeResponseLexer.bestPartialMatch(data);
}

Lexer::MatchResult Modem::responseResult()
{
	return m_compositeResponseLexer.result();
}

const std::string & Modem::matchedResponseToken() const
{
	return m_compositeResponseLexer.token();
}

Modem::ResponseState Modem::matchedResponseState() const
{
	return m_compositeResponseLexer.matchedLexer()->responseState();
}

std::string Modem::responseStateAsText(ResponseState responseState)
{
	#define RETURN_MODEM_RESPONSE_STATE_AS_TEXT( name, value ) case name: return #name;

	switch ( responseState )
	{
		FOR_EACH_MODEM_RESPONSE_STATE( RETURN_MODEM_RESPONSE_STATE_AS_TEXT )
		default: return DevIO::kit::FormatedString("Unknown response state (0x%X)") % responseState;
	}

	#undef RETURN_MODEM_RESPONSE_STATE_AS_TEXT
}

void Modem::findResponses(const ServNT::Registry::Key & responsesKey)
{
	for ( ServNT::Registry::ValueIterator valueIterator = responsesKey.beginValue(); valueIterator != responsesKey.endValue(); ++valueIterator )
	{
		std::string responseToken = valueIterator->name;
		ResponseState responseState;

		if ( valueIterator->type == REG_BINARY )
		{
			std::string responseValue = responsesKey.queryValueString( responseToken );

			if ( responseValue.size() != sizeof ResponseData )
				throw BadBinarySizeError::create("Error: bad registry value size of %s in %s") % valueIterator->name % responsesKey.absoluteName();

			const ResponseData & responseData = *reinterpret_cast<const ResponseData *>( responseValue.data() );
			responseState = static_cast<ResponseState>( responseData.responseState );
		}
		else if ( valueIterator->type == REG_DWORD )
		{
			responseState = static_cast<ResponseState>( responsesKey.queryValueDWORD( responseToken ) );
		}
		else
		{
			continue;
		}

		responseToken = expandMacros( responseToken );
		m_compositeResponseLexer.addToken( new ResponseLexer(responseToken, responseState) );
	}
}

void Modem::findCommands(Commands & commands, const ServNT::Registry::Key & key, const std::string & name, bool required)
{
	ServNT::Registry::Key commandsKey;

	try
	{
		commandsKey = key.openSubKey(name, KEY_QUERY_VALUE);
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( required || e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
		else
			return;
	}

	const boost::regex valueNameFilter( "[0-9]+" );

	for ( ServNT::Registry::ValueIterator valueIterator = commandsKey.beginValue(); valueIterator != commandsKey.endValue(); ++valueIterator )
	{
		if ( valueIterator->type != REG_SZ && valueIterator->type != REG_EXPAND_SZ ) continue;
		if ( !boost::regex_match(valueIterator->name, valueNameFilter) ) continue;

		commands[ valueIterator->name ] = expandMacros( commandsKey.queryValueString( valueIterator->name ) );
	}
}

void Modem::findCommand(std::string & command, const ServNT::Registry::Key & key, const std::string & name, bool required, bool expand)
{
	try
	{
		std::string value = key.queryValueString(name);
		if ( expand )
			value = expandMacros(value);
		command = value;
	}
	catch ( ServNT::Registry::ErrorSystem & e )
	{
		if ( required || e.errorCode != ERROR_FILE_NOT_FOUND )
			throw;
	}
}

std::string Modem::expandMacros(const std::string & command)
{
	std::string expandedCommand;
	expandedCommand = expandMacro(command, "<cr>", "\r");
	expandedCommand = expandMacro(expandedCommand, "<lf>", "\n");
	expandedCommand = expandMacro(expandedCommand, "<<", "<");
	expandedCommand = expandBinaryMacro(expandedCommand);
	return expandedCommand;
}

std::string Modem::expandMacro(const std::string & command, const char * from, const char * to)
{
	const boost::regex filter(from, boost::regex::icase);
	return boost::regex_replace(command, filter, to);
}

std::string Modem::expandBinaryMacro(const std::string & command)
{
	const boost::regex filter("<h([0-9A-F]{2})>", boost::regex::icase);

	boost::sregex_iterator it( command.begin(), command.end(), filter );
	boost::sregex_iterator end;

	if ( it == end )
		return command;

	std::string suffix;
	std::ostringstream expandedCommand;

	do
	{
		expandedCommand << it->prefix();

		std::istringstream charCode( it->str(1) );
		unsigned short c;
		charCode >> std::hex >> c;
		expandedCommand << static_cast<char>(c);

		suffix = it->suffix();
		++it;
	}
	while ( it != end );

	expandedCommand << suffix;
	return expandedCommand.str();
}


// class Modem::ResponseLexer

Modem::ResponseLexer::ResponseLexer(const std::string & token, ResponseState responseState)
	: SimpleLexer( token )
	, m_responseState( responseState )
{
}


} }

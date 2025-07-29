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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#define _DEVIO_KIT_

#include "DevIoKitParameter.h"
#include <map>

//-----------------------------------------------------------------------------
// class DevIOParameter
//-----------------------------------------------------------------------------
const char * DevIOParameterDescription::NoValue = reinterpret_cast<const char *>(1);

//-----------------------------------------------------------------------------
// class DevIOParameter
//-----------------------------------------------------------------------------
DevIOParameter::DevIOParameter()
	: m_formalParameter(0)
	, m_isSet(0)
{
}

DevIOParameter::~DevIOParameter()
{
}

DevIOParameter::DevIOParameter(const DevIOParameterFormal * formalParameter)
	: m_formalParameter(formalParameter)
	, m_isSet(0)
{
}

DevIOParameter & DevIOParameter::orIn(int argc, char * argv[])
{
	if ( m_isSet || !m_formalParameter || !m_formalParameter->key ) return *this;

	int argIndex = 0;
	while ( argIndex < argc )
	{
		if ( strcmp(argv[argIndex], m_formalParameter->key) == 0 )
		{
			if ( m_formalParameter->hasNoValue() )
			{
				m_isSet = true;
			}
			else
			{
				++argIndex;
				if ( argIndex < argc )
				{
					m_isSet = true;
					m_value = argv[argIndex];
				}
			}

		break;
		}

	++argIndex;
	}

	return *this;
}

DevIOParameter & DevIOParameter::orIn(const char * pszText)
{
	if ( m_isSet || !m_formalParameter || !m_formalParameter->key ) return *this;

	// Chercher la clef dans pszText
	const char * pszTextLast = pszText + strlen(pszText);
	size_t keySize = strlen(m_formalParameter->key);
	const char * pszArg = pszText;

	do
	{
		const char * pszFoundKeyFirst = strstr(pszArg, m_formalParameter->key);

		if ( pszFoundKeyFirst == 0 ) return *this; // Clef non trouvée

		pszArg = pszFoundKeyFirst + keySize;
	}
	while ( pszArg < pszTextLast && !isspace(*pszArg) );

	if ( m_formalParameter->hasNoValue() )
	{
		m_isSet = true;
		return *this;
	}

	// Chercher la valeur dans pszText.
	// Ignorer les espaces entre la clef et la valeur
	while ( pszArg < pszTextLast && isspace(*pszArg) )
	{
		++pszArg;
	}

	if ( pszArg == pszTextLast ) return *this; // Valeur non trouvée

	// Vérifier si la valeur est entre guillemets
	bool bQuoted = (*pszArg == '"');
	if ( bQuoted )
	{
		++pszArg;

		if ( pszArg == pszTextLast ) return *this; // Valeur non trouvée
	}

	// Copier les caractères de la valeur
	while ( pszArg < pszTextLast &&
			( bQuoted && *pszArg != '"' || !bQuoted && !isspace(*pszArg) ) )
	{
		m_value += *pszArg;
		++pszArg;
	}

	m_isSet = true;
	return *this;
}

bool DevIOParameter::isSet()
{
	return m_isSet;
}

bool DevIOParameter::getValue(std::string & value) const
{
	if ( !m_formalParameter || !m_formalParameter->key || m_formalParameter->hasNoValue() ) return false;

	if ( m_isSet )
	{
		value = m_value;
		return true;
	}

	if ( !m_formalParameter->defaultValue ) return false;

	value = m_formalParameter->defaultValue;
	return true;
}

bool DevIOParameter::getValue(unsigned long & value) const
{
	std::string szValue;
	if ( !getValue(szValue) ) return false;

	value = strtoul(szValue.c_str(), 0, 0);
	return true;
}

bool DevIOParameter::getValue(long & value) const
{
	std::string szValue;
	if ( !getValue(szValue) ) return false;

	value = strtol(szValue.c_str(), 0, 0);
	return true;
}

bool DevIOParameter::getValue(unsigned short & value) const
{
	unsigned long ulValue;
	if ( !getValue(ulValue) ) return false;

	value = ulValue;
	return true;
}

bool DevIOParameter::getValue(short & value) const
{
	long lValue;
	if ( !getValue(lValue) ) return false;

	value = lValue;
	return true;
}

bool DevIOParameter::getValue(unsigned char & value) const
{
	unsigned long ulValue;
	if ( !getValue(ulValue) ) return false;

	value = ulValue;
	return true;
}

bool DevIOParameter::getValue(char & value) const
{
	long lValue;
	if ( !getValue(lValue) ) return false;

	value = lValue;
	return true;
}

const DevIOParameterFormal & DevIOParameter::formal() const
{
	return *m_formalParameter;
}

bool DevIOParameter::getValue(Vc8ToVc6Base & value) const
{
	std::string szValue;
	if ( !getValue(szValue) ) return false;

	value.set(szValue);
	return true;
}

//-----------------------------------------------------------------------------
// class DevIOParameterFormal
//-----------------------------------------------------------------------------
DevIOParameter::Vc8ToVc6Base::Vc8ToVc6Base()
	: vc6Size(0)
	, vc6Buffer(0)
{
}

DevIOParameter::Vc8ToVc6Base::~Vc8ToVc6Base()
{
	if ( vc6Buffer ) delete vc6Buffer;
}

void DevIOParameter::Vc8ToVc6Base::set(const std::string & value)
{
	if ( vc6Buffer )
	{
		delete vc6Buffer;
		vc6Buffer = 0;
	}

	vc6Size = value.size();

	if ( vc6Size )
	{
		vc6Buffer = new char[vc6Size];
		memcpy(vc6Buffer, value.data(), vc6Size);
	}
}

//-----------------------------------------------------------------------------
// class DevIOParameterFormal
//-----------------------------------------------------------------------------
DevIOParameterFormal::DevIOParameterFormal()
{
	id = -1;
	key = 0;
	defaultValue = 0;
}

DevIOParameterFormal::~DevIOParameterFormal()
{
}

bool DevIOParameterFormal::hasNoValue() const
{
	return defaultValue == NoValue;
}

DevIOParameter DevIOParameterFormal::in(int argc, char * argv[]) const
{
	return DevIOParameter(this).orIn(argc, argv);
}

DevIOParameter DevIOParameterFormal::in(const char * pszText) const
{
	return DevIOParameter(this).orIn(pszText);
}

DevIOParameter DevIOParameterFormal::get() const
{
	return DevIOParameter(this);
}

DevIOParameterFormal & DevIOParameterFormal::operator=(const DevIOParameterDescription & rhs)
{
	DevIOParameterDescription::operator=(rhs);
	return *this;
}

//-----------------------------------------------------------------------------
// class DevIOParameters
//-----------------------------------------------------------------------------
class DevIOParameters::Details
{
	public:
		typedef std::map< int, DevIOParameterFormal > Parameters;
		Parameters parameters;
};

DevIOParameters::DevIOParameters(
	size_t nbDescriptions,
	DevIOParameterDescription descriptions[]
	)
	: m_details( new Details() )
{
	for ( size_t descriptionIndex = 0; descriptionIndex != nbDescriptions; ++descriptionIndex )
	{
		m_details->parameters[ descriptions[descriptionIndex].id ] = descriptions[descriptionIndex];
	}
}

DevIOParameters::~DevIOParameters()
{
	delete m_details;
}

const DevIOParameterFormal & DevIOParameters::operator[](int id) const
{
	DevIOParameterFormal & result = m_details->parameters[id];
	if ( result.id != id ) result.id = id; // Cas où id n'est pas dans la liste
	return result;
}

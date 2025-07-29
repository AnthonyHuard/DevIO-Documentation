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
   #pragma warning( disable : 4786 )
#endif

#include "Lexer.h"

namespace DevIO { namespace ICModem {


// class SimpleLexer

SimpleLexer::SimpleLexer(const std::string & token)
	: m_matchResult( token.empty() ? DontMatch : PartialMatch )
	, m_token( token )
	, m_tokenIt( m_token.begin() )
{
}

void SimpleLexer::setToken(const std::string & token)
{
	m_matchResult = token.empty() ? DontMatch : PartialMatch;
	m_token = token;
	m_tokenIt = m_token.begin();
}

void SimpleLexer::reset()
{
	m_matchResult = m_token.empty() ? DontMatch : PartialMatch;
	m_tokenIt = m_token.begin();
}

Lexer::MatchResult SimpleLexer::parse(char c)
{
	if ( m_matchResult != PartialMatch )
		return m_matchResult;

	if ( *m_tokenIt == c )
	{
		++m_tokenIt;

		if ( m_tokenIt == m_token.end() )
		{
			m_matchResult = FullMatch;
		}
	}
	else
	{
		m_matchResult = DontMatch;
	}

	return m_matchResult;
}

Lexer::MatchResult SimpleLexer::bestPartialMatch(const std::string data)
{
	if ( data.find(m_token) != 0 )
		m_matchResult = DontMatch; // data ne commence pas par m_token
	else if ( data.size() == m_token.size() )
		m_matchResult = FullMatch; // data == m_token
	else
		m_matchResult = PartialMatch; // data commence par m_token

	return m_matchResult;
}


// class CompositeLexer

CompositeLexer::CompositeLexer()
	: m_matchResult( PartialMatch )
	, m_matchedLexerIndex( 0 )
{
}

void CompositeLexer::reset()
{
	for ( Lexers::iterator it = m_lexers.begin(); it != m_lexers.end(); ++it )
	{
		(*it)->reset();
	}

	m_matchResult = PartialMatch;
	m_matchedLexerIndex = 0;
}

Lexer::MatchResult CompositeLexer::parse(char c)
{
	if ( m_matchResult != PartialMatch )
		return m_matchResult;

	m_matchResult = DontMatch;
	size_t index = 0;

	for ( Lexers::iterator it = m_lexers.begin(); it != m_lexers.end(); ++it, ++index )
	{
		switch ( (*it)->parse(c) )
		{
			case PartialMatch:
			{
				m_matchResult = PartialMatch;
				break;
			}

			case FullMatch:
			{
				if ( m_matchResult == DontMatch )
				{
					m_matchResult = FullMatch;
					m_matchedLexerIndex = index;
				}
				else if ( m_matchResult == FullMatch )
				{
					if ( (*it)->token().size() > token().size() )
					{
						m_matchedLexerIndex = index;
					}
				}
				break;
			}
		}
	}

	return m_matchResult;
}

Lexer::MatchResult CompositeLexer::bestPartialMatch(const std::string data)
{
	m_matchResult = DontMatch;
	size_t index = 0;

	for ( Lexers::iterator it = m_lexers.begin(); it != m_lexers.end(); ++it, ++index )
	{
		MatchResult localResult = (*it)->bestPartialMatch(data);

		if ( localResult == DontMatch )
			continue;

		if ( m_matchResult == DontMatch )
		{
			m_matchResult = localResult;
			m_matchedLexerIndex = index;
		}
		else if ( (*it)->token().size() > token().size() )
		{
			m_matchResult = localResult;
			m_matchedLexerIndex = index;
		}
	}

	return m_matchResult;
}

void CompositeLexer::addToken(Lexer * lexer)
{
	m_lexers.push_back( Lexer::Ptr(lexer) );
}


} }

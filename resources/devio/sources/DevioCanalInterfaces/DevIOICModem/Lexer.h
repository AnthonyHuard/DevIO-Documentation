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

#ifndef Lexer_h
#define Lexer_h

#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>

namespace DevIO { namespace ICModem {

	class Lexer
	{
		public:
			typedef boost::shared_ptr<Lexer> Ptr;

			enum MatchResult { PartialMatch, FullMatch, DontMatch };

			virtual ~Lexer() {}

			virtual void reset() {}
			virtual MatchResult parse(char c) = 0;
			virtual MatchResult bestPartialMatch(const std::string data) = 0;
			virtual MatchResult result() const = 0;
			virtual const std::string & token() const = 0;

		protected:
			Lexer() {}
	};

	class SimpleLexer : public Lexer
	{
		public:
			typedef boost::shared_ptr<SimpleLexer> Ptr;

			SimpleLexer(const std::string & token = "");

			void setToken(const std::string & token);

			virtual void reset();
			virtual MatchResult parse(char c);
			virtual MatchResult result() const
				{ return m_matchResult; }
			virtual const std::string & token() const
				{ return m_token; }
			virtual MatchResult bestPartialMatch(const std::string data);

		private:
			MatchResult m_matchResult;
			std::string m_token;
			std::string::const_iterator m_tokenIt;
	};

	/// Si au moins un Lexer est PartialMatch, le CompositeLexer est PartialMatch
	/// Sinon:
	/// Si tous les Lexer sont DontMatch, le CompositeLexer est DontMatch
	/// Sinon:
	/// Le CompositeLexer est FullMatch et le Lexer sélectionné
	/// est le Lexer FullMatch avec le token le plus long
	///
	class CompositeLexer : public Lexer
	{
		public:
			typedef boost::shared_ptr<CompositeLexer> Ptr;

			CompositeLexer();

			virtual void reset();
			virtual MatchResult parse(char c);
			virtual MatchResult result() const
				{ return m_matchResult; }
			virtual const std::string & token() const
				{ return m_lexers[ m_matchedLexerIndex ]->token(); }
			virtual MatchResult bestPartialMatch(const std::string data);

			Lexer::Ptr matchedLexer() const
				{ return m_lexers[ m_matchedLexerIndex ]; }

			void addToken(Lexer * lexer);

		private:
			typedef std::vector<Lexer::Ptr> Lexers;
			Lexers m_lexers;
			MatchResult m_matchResult;
			size_t m_matchedLexerIndex;
	};

	template <class L>
	class CompositeLexerOf : public CompositeLexer
	{
		public:
			boost::shared_ptr<L> matchedLexer() const
			{
				return boost::static_pointer_cast<L>( CompositeLexer::matchedLexer() );
			}

			void addToken(L * lexer)
			{
				CompositeLexer::addToken( lexer );
			}

		private:
			void addToken(Lexer * lexer); // Masquer l'ajout générique
	};

} }

#endif // Lexer_h

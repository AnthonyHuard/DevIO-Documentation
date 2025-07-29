#ifndef BASE64_HPP
#define BASE64_HPP

#include <string>
#include <iterator>
#include <locale>

namespace DevIO { namespace kit
   {
   /// @brief Permet de coder et de décoder des suites d'octets vers
   /// le format Base64 MIME
   ///
   /// cf RFC 1421 et RFC 2045
   ///
   /// Voir Base64Mime::encode pour des examples de codage. \n
   /// Voir Base64Mime::decode pour des examples de décodage.
   ///
   class Base64Mime
      {
      public:
	 /// @brief Valeurs prédéfinies utilisables pour le paramètre @a lineSize de Base64Mime::encode()
	 enum LineSize {
	    InfiniteLineSize = 0,	  ///< Pas de saut de ligne ajouté
	    DefaultLineSize = 76	  ///< Taille de ligne par défaut: 76 caractères
	    };

	 /// @brief Permet de coder une suite d'octets vers le format Base64.
	 ///
	 /// Example 1: \n
	 /// Code en Base64 tout ce qui entre par le flux d'entré standard
	 /// vers le flux de sortie standard, en sautant à la ligne tous les
	 /// 76 caractères
	 /// @code
	 /// #include "types\base64.hpp"
	 /// #include <iostream>
	 /// 
	 /// int main(int argc, char *argv[])
	 ///    {
	 ///    technilog::Base64Mime::encode(
	 ///	   std::istream_iterator<char>(std::cin),
	 ///       std::istream_iterator<char>(),
	 ///       std::ostream_iterator<char>(std::cout)
	 ///	   );
	 ///    return 0;
	 ///    }
	 /// @endcode
	 /// 
	 /// Example 2: \n
	 /// Code en Base64 le contenu de la chaine stringToEncode
	 /// vers la chaine encodedString
	 /// @code
	 /// #include "types\base64.hpp"
	 /// 
	 /// int main(int argc, char *argv[])
	 ///    {
	 ///    std::string stringToEncode = someBinaryData;
	 ///    std::string encodedString;
	 /// 
	 ///    technilog::Base64Mime::encode(
	 ///       stringToEncode.begin(),
	 ///       stringToEncode.end(),
	 ///       std::inserter( encodedString, encodedString.end() ),
	 ///       technilog::Base64Mime::InfiniteLineSize
	 ///       );
	 /// 
	 ///    return 0;
	 ///    }
	 /// @endcode
	 ///
	 /// @return Iterateur sur la fin du conteneur résultat
	 ///
	 template<class InputIterator, class OutputIterator>
	 static OutputIterator encode(
	    InputIterator inputFirst,			 ///< Iterateur sur le début du conteneur à coder
	    InputIterator inputLast,			 ///< Iterateur sur la fin du conteneur à coder
	    OutputIterator output,			 ///< Iterateur sur le début du conteneur résultat
	    unsigned int lineSize,			 ///< Taille maximum des lignes dans le conteneur résultat. \n
							 ///< Les valeurs prédéfinies de Base64Mime::LineSize
							 ///< peuvent être utilisées. \n
							 ///< (valeur par défaut: Base64Mime::DefaultLineSize)
	    const std::string & lineBreak		 ///< Chaine utilisée pour sauter à la ligne \n
							 ///< (valeur par défaut: "\n")
	    )
	    {
	    const unsigned char base64Table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	    unsigned char inputBloc[3];

	    // Construire un adaptateur basé sur l'iterateur de sortie
	    // pour sauter à la ligne tous les lineSize caractères
	    LineOutputIterator<OutputIterator> lineOutput(output, lineSize, lineBreak);

	    // Tant qu'il reste des données
	    while ( inputFirst != inputLast )
	       {
	       // Lire les 3 octets du bloc d'entrée
	       size_t inputBlocSize = 0;
	       for ( size_t inputOffset = 0; inputOffset < 3; ++inputOffset )
		  {
		  if ( inputFirst != inputLast )
		     {
		     inputBloc[inputOffset] = *inputFirst;
		     ++inputFirst;
		     ++inputBlocSize;
		     }
		  else
		     {
		     inputBloc[inputOffset] = 0;
		     }
		  }

	       // Ecrire les 4 octets du bloc de sortie
	       lineOutput = base64Table[ inputBloc[0] >> 2 ];
	       lineOutput = base64Table[ ((inputBloc[0] & 0x03) << 4) | ((inputBloc[1] & 0xF0) >> 4) ];
	       if ( inputBlocSize == 1 )
		  {
		  lineOutput = '=';
		  lineOutput = '=';
		  }
	       else
		  {
		  lineOutput = base64Table[ ((inputBloc[1] & 0x0F) << 2) | (inputBloc[2] >> 6) ];
		  if ( inputBlocSize == 2 )
		     {
		     lineOutput = '=';
		     }
		  else
		     {
		     lineOutput = base64Table[ inputBloc[2] & 0x3F ];
		     }
		  }
	       }

	    return lineOutput;
	    }

	 /// Voir Base64Mime::encode
	 template<class InputIterator, class OutputIterator>
	 static OutputIterator encode(
	    InputIterator inputFirst,
	    InputIterator inputLast,
	    OutputIterator output,
	    unsigned int lineSize
	    )
	    {
	    return encode(inputFirst, inputLast, output, lineSize, "\n");
	    }

	 /// Voir Base64Mime::encode
	 template<class InputIterator, class OutputIterator>
	 static OutputIterator encode(
	    InputIterator inputFirst,
	    InputIterator inputLast,
	    OutputIterator output
	    )
	    {
	    return encode(inputFirst, inputLast, output, DefaultLineSize);
	    }

	 /// @brief Combinaison de valeurs de Base64Mime::DecodePolicy
	 typedef int DecodePolicies;

	 /// @brief Options de traitement des erreurs pour la fonction Base64Mime::decode
	 enum DecodePolicy {
	    StopOnAllError = 0,		  ///< Retourner une erreur pour tout caractère non reconnu.
	    IgnoreInvalidChar = 1,	  ///< Traiter les caractères non reconnus comme des espaces.
	    IgnoreRemainingData = 2	  ///< Dans le cas ou les données à décoder se terminent par un ou des caractères
					  ///< de padding '=', traiter les caractères qui suivent comme des espaces.
	    };

	 /// @brief Valeurs retournées par la fonction Base64Mime::decode()
	 enum DecodeResult {
	    Complete,			  ///< Décodage terminé avec succès.
	    RemainingData,		  ///< Il reste des caractères après le ou les caractères de padding '='.
	    Incomplete,			  ///< Il manque des caractères pour terminer le décodage du bloc d'octets en cours.
	    InvalidChar			  ///< Il y a un caractère non reconnu dans les données à décoder.
	    };

	 /// @brief Permet de décoder une suite de caractères depuis le format Base64.
	 ///
	 /// Example 1: \n
	 /// Décode tout ce qui entre par le flux d'entré standard
	 /// vers le flux de sortie standard, en ignorant les espaces
	 /// et les sauts de ligne
	 /// @code
	 /// #include "types\base64.hpp"
	 /// #include <iostream>
	 /// 
	 /// int main(int argc, char *argv[])
	 ///    {
	 ///    technilog::Base64Mime::DecodeResult decodeResult = technilog::Base64Mime::decode(
	 ///       std::istream_iterator<char>(std::cin),
	 ///       std::istream_iterator<char>(),
	 ///       std::ostream_iterator<char>(std::cout)
	 ///       );
	 /// 
	 ///    if ( decodeResult != technilog::Base64Mime::Complete )
	 ///       {
	 ///       std::cout << "Erreur de decodage" << std::endl;
	 ///       }
	 /// 
	 ///    return 0;
	 ///    }
	 /// @endcode
	 ///
	 /// Example 2: \n
	 /// Décode le contenu de la chaine stringToDecode
	 /// vers la chaine decodedString, en ignorant les espaces
	 /// et les sauts de ligne
	 /// @code
	 /// #include "types\base64.hpp"
	 /// #include <iostream>
	 /// 
	 /// int main(int argc, char *argv[])
	 ///    {
	 ///    std::string stringToDecode;
	 ///    std::string decodedString;
	 /// 
	 ///    technilog::Base64Mime::DecodeResult decodeResult = technilog::Base64Mime::decode(
	 ///       stringToDecode.begin(),
	 ///       stringToDecode.end(),
	 ///       std::inserter( decodedString, decodedString.end() )
	 ///       );
	 /// 
	 ///    if ( decodeResult != technilog::Base64Mime::Complete )
	 ///       {
	 ///       std::cout << "Erreur de decodage" << std::endl;
	 ///       }
	 /// 
	 ///    return 0;
	 ///    }
	 /// @endcode
	 ///
	 /// @return Une des valeurs de Base64Mime::DecodeResult
	 ///
	 template<class InputIterator, class OutputIterator>
	 static DecodeResult decode(
	    InputIterator inputFirst,		///< Iterateur sur le début du conteneur à décoder
	    InputIterator inputLast,		///< Iterateur sur la fin du conteneur à décoder
	    OutputIterator & output,		///< En entrée: Iterateur sur le début du conteneur résultat \n
						///< En sortie: Iterateur sur la fin du conteneur résultat
	    DecodePolicies decodePolicies,	///< Options de traitement des erreurs. \n
						///< Combinaison de valeurs de Base64Mime::DecodePolicy. \n
						///< (valeur par défaut: Base64Mime::StopOnAllError)
	    std::locale aLocale			///< Locale utilisée pour identifier les caractères d'espacement
						///< à ignorer dans le conteneur à décoder. \n
						///< Les caractères d'espacement sont identifiés par la fonction
						///< std::isspace() \n
						///< (valeur par défaut: locale globale)
	    )
	    {
	    unsigned char inputBloc[4];
	    bool paddingFound = false;

	    // Construire un adaptateur basé sur l'iterateur d'entré
	    // pour ignorer les caractères d'espacement
	    LineInputIterator<InputIterator> lineInput(inputFirst, inputLast, decodePolicies, aLocale);

	    // Tant qu'il reste des données et qu'on a pas trouvé de padding
	    while ( !paddingFound && !lineInput.endOfData() )
	       {
	       // Lire les 4 octets du bloc d'entrée
	       size_t inputBlocSize = 0;
	       for ( size_t inputOffset = 0; inputOffset < 4; ++inputOffset )
		  {
		  if ( !lineInput.endOfData() )
		     {
		     inputBloc[inputOffset] = *lineInput;
		     ++lineInput;

		     if ( paddingFound )
			{
			// Un caractères de padding ne peut être suivi que d'un autre caractères de padding
			if ( inputBloc[inputOffset] != LineInputIterator<InputIterator>::Padding )
			   {
			   return InvalidChar;
			   }
			}
		     else
			{
			if ( inputBloc[inputOffset] == LineInputIterator<InputIterator>::Invalid )
			   {
			   return InvalidChar;
			   }
			else if ( inputBloc[inputOffset] == LineInputIterator<InputIterator>::Padding )
			   {
			   paddingFound = true;
			   inputBloc[inputOffset] = 0;
			   }
			else
			   {
			   ++inputBlocSize;
			   }
			}
		     }
		  else
		     {
		     return Incomplete;
		     }
		  }

	       // Ecrire les 3 octets du bloc de sortie
	       if ( inputBlocSize > 1 )
		  {
		  *output = (inputBloc[0] << 2) | (inputBloc[1] >> 4);
		  ++output;
		  if ( inputBlocSize > 2 )
		     {
		     *output = (inputBloc[1] << 4) | (inputBloc[2] >> 2);
		     ++output;
		     if ( inputBlocSize > 3 )
			{
			*output = (inputBloc[2] << 6) | inputBloc[3];
			++output;
			}
		     }
		  }
	       }

	    // Verifier s'il reste des données
	    if ( !(decodePolicies & IgnoreRemainingData) && !lineInput.endOfData() )
	       {
	       return RemainingData;
	       }

	    return Complete;
	    }

	 /// Voir Base64Mime::decode
	 template<class InputIterator, class OutputIterator>
	 static DecodeResult decode(
	    InputIterator inputFirst,
	    InputIterator inputLast,
	    OutputIterator & output,
	    DecodePolicies decodePolicies
	    )
	    {
	    return decode( inputFirst, inputLast, output, decodePolicies, std::locale() );
	    }

	 /// Voir Base64Mime::decode
	 template<class InputIterator, class OutputIterator>
	 static DecodeResult decode(
	    InputIterator inputFirst,
	    InputIterator inputLast,
	    OutputIterator & output
	    )
	    {
	    return decode(inputFirst, inputLast, output, StopOnAllError);
	    }

      private:
	 /// @brief Permet d'ajouter des caractères dans un OutputIterator en sautant à la ligne quand c'est nécessaire
	 template <class OutputIterator> class LineOutputIterator
	    {
	    public:
	       LineOutputIterator(OutputIterator outputIterator, unsigned int maxLineSize, const std::string & lineBreak)
		  : outputIterator_(outputIterator)
		  , maxLineSize_(maxLineSize)
		  , lineBreak_(lineBreak)
		  , lineSize_(0)
		  {}

	       /// @brief Ajoute un caractère et incrémente outputIterator
	       LineOutputIterator & operator=(unsigned char c)
		  {
		  if ( maxLineSize_ != InfiniteLineSize )
		     {
		     if ( lineSize_ == maxLineSize_ )
			{
			// Ajouter un saut de ligne
			for ( std::string::const_iterator lineBreakIt = lineBreak_.begin(); lineBreakIt != lineBreak_.end(); ++lineBreakIt )
			   {
			   *outputIterator_ = *lineBreakIt;
			   ++outputIterator_;
			   }
			lineSize_ = 1;
			}
		     else
			{
			++lineSize_;
			}
		     }
		  *outputIterator_ = c;
		  ++outputIterator_;
		  return *this;
		  }

	       operator OutputIterator()
		  {
		  return outputIterator_;
		  }

	    private:
	       OutputIterator outputIterator_;
	       unsigned int maxLineSize_;
	       const std::string & lineBreak_;
	       unsigned int lineSize_;
	    };

	 /// @brief Permet d'extraire et de décoder des caractères depuis un InputIterator
	 /// en ignorant les caractères d'espacement
	 template <class InputIterator> class LineInputIterator
	    {
	    public:
	       enum DecodedChar { Unknown = 0xFF, Padding = 0xFE, Space = 0xFD, Invalid = 0xFC };

	       LineInputIterator(InputIterator inputFirst, const InputIterator & inputLast, DecodePolicies decodePolicies, std::locale aLocale)
		  : inputFirst_(inputFirst)
		  , inputLast_(inputLast)
		  , decodePolicies_(decodePolicies)
		  , locale_(aLocale)
		  , c_(Unknown)
		  {
		  }

	       /// @brief Verifie si inputFirst a atteint inputLast, en ignorant les caractères d'espacement
	       bool endOfData()
		  {
		  if ( inputFirst_ == inputLast_ )
		     {
		     return true;
		     }

		  if ( c_ == Unknown )
		     {
		     c_ = decode( *inputFirst_ );
		     while ( c_ == Space )
			{
			++inputFirst_;
			if ( inputFirst_ == inputLast_ )
			   {
			   c_ = Unknown;
			   return true;
			   }
			c_ = decode( *inputFirst_ );
			}
		     }

		  return false;
		  }

	       unsigned char operator*()
		  {
		  return c_;
		  }

	       LineInputIterator & operator++()
		  {
		  ++inputFirst_;
		  c_ = Unknown;
		  return *this;
		  }

	    private:
	       unsigned char decode(unsigned char c)
		  {
		  if ( 'A' <= c && c <= 'Z' )
		     {
		     c -= 'A';
		     }
		  else if ( 'a' <= c && c <= 'z' )
		     {
		     c -= 'a' - 26;
		     }
		  else if ( '0' <= c && c <= '9' )
		     {
		     c += 52 - '0';
		     }
		  else if ( c == '+' )
		     {
		     c = 62;
		     }
		  else if ( c == '/' )
		     {
		     c = 63;
		     }
		  else if ( c == '=' )
		     {
		     c = Padding;
		     }
		  else if ( (decodePolicies_ & IgnoreInvalidChar) || std::isspace(c, locale_) )
		     {
		     c = Space;
		     }
		  else
		     {
		     c = Invalid;
		     }
		  return c;
		  }

	       InputIterator inputFirst_;
	       const InputIterator & inputLast_;
	       DecodePolicies decodePolicies_;
	       std::locale locale_;
	       unsigned char c_;
	    };

      };
   }
   }

#endif // BASE64_HPP

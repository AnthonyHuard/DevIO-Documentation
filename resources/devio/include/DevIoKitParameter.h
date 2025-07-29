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

#ifndef DevIoKitParameter_h
#define DevIoKitParameter_h

#include <string>

#include "DevIoKitNonCopiable.h"
#include "DevIOKit.h"

#define DEVIO_PARAMETER_NUMBER_DETAIL(n) #n

#define DEVIO_PARAMETER_NUMBER(n) DEVIO_PARAMETER_NUMBER_DETAIL(n)

class DEVIO_KIT DevIOParameterFormal;

//-----------------------------------------------------------------------------
/// @brief Décrit un paramètre formel
///
/// Permet d'initialiser la liste des paramètres formels à l'aide d'un tableau
/// initialisé statiquement
struct DEVIO_KIT DevIOParameterDescription
{
	static const char * NoValue;

	int id;						///< Identifiant unique
	const char * key;			///< Clef à rechercher dans la source des paramètres réels
	const char * defaultValue;	///< Valeur par défaut.
								///< Si defaultValue == 0, le paramètre est obligatoire.
								///< Si defaultValue == NoValue, le paramètre n'a pas de valeur.
};

//-----------------------------------------------------------------------------
/// @brief Represente un paramètre réel
class DEVIO_KIT DevIOParameter
{
	public:
		DevIOParameter();
		~DevIOParameter();

		/// @brief Recherche le paramètre dans la source (argc, argv) s'il n'a pas déja été trouvé
		DevIOParameter & orIn(int argc, char * argv[]);

		/// @brief Recherche le paramètre dans la source pszText s'il n'a pas déja été trouvé
		DevIOParameter & orIn(const char * pszText);

		/// @brief Retourne true si le paramètre à été trouvé dans une source
		bool isSet();

		/// @brief Obtient la valeur du paramètre réel
		///
		/// Si le paramètre n'est trouvé dans aucune source, la valeur retourné
		/// est la valeur par défaut.
		///
		/// S'il n'y a pas de valeur par défaut, getValue retourne false.
#if !defined(_MSC_VER) || (_MSC_VER <= 1200) || (_MSC_VER >= 1600)
		bool getValue(std::string & value) const;
#endif

		/// @copydoc getValue(std::string &)
		///
		/// Si la valeur ne peut pas être convertie dans le type demandé, getValue retourne false.
		bool getValue(unsigned long & value) const;

		/// @copydoc getValue(unsigned long &)
		bool getValue(long & value) const;

		/// @copydoc getValue(unsigned long &)
		bool getValue(unsigned short & value) const;

		/// @copydoc getValue(unsigned long &)
		bool getValue(short & value) const;

		/// @copydoc getValue(unsigned long &)
		bool getValue(unsigned char & value) const;

		/// @copydoc getValue(unsigned long &)
		bool getValue(char & value) const;

		/// @brief Retourne le paramètre formel qui a créé ce paramètre réel
		const DevIOParameterFormal & formal() const;

		class DEVIO_KIT Vc8ToVc6Base
		{
			public:
				~Vc8ToVc6Base();

			protected:
				Vc8ToVc6Base();

				size_t vc6Size;
				char * vc6Buffer;

			private:
				void set(const std::string & value);

			friend class DevIOParameter;
		};

		template<class T>
		class Vc8ToVc6 : public Vc8ToVc6Base
		{
			public:
				Vc8ToVc6(T & value) : m_vc8Value(value) {}

				~Vc8ToVc6()
				{
					if ( vc6Size )
					{
						m_vc8Value.assign(vc6Buffer, vc6Size);
					}
					else
					{
						m_vc8Value.erase();
					}
				}

			private:
				T & m_vc8Value;
		};

		template<class T> static Vc8ToVc6<T> vc8ToVc6(T & value) { return Vc8ToVc6<T>(value); }

		/// @copydoc getValue(unsigned long &)
		///
		/// Hack pour retourner une chaine depuis cette dll compilée avec VC6
		/// vers une fonction appelante compilée avec VC8
		bool getValue(Vc8ToVc6Base & value) const;

	private:
		DevIOParameter(const DevIOParameterFormal * formalParameter);

		const DevIOParameterFormal * m_formalParameter;
		bool m_isSet;
		std::string m_value;

	friend class DevIOParameterFormal;
};

//-----------------------------------------------------------------------------
/// @brief Represente un paramètre formel
class DEVIO_KIT DevIOParameterFormal : public DevIOParameterDescription
{
	public:
		DevIOParameterFormal();
		~DevIOParameterFormal();

		/// @brief Retourne true si defaultValue == NoValue
		bool hasNoValue() const;

		/// @brief Retourne un paramètre réel qui est recherché dans la source (argc, argv)
		DevIOParameter in(int argc, char * argv[]) const;

		/// @brief Retourne un paramètre réel qui est recherché dans la source pszText
		DevIOParameter in(const char * pszText) const;

		/// @brief Retourne un paramètre réel sans source
		///
		/// Utile pour ajouter la 1ère source de manière conditionnelle
		DevIOParameter get() const;

	private:
		DevIOParameterFormal & operator=(const DevIOParameterDescription & rhs);

	friend class DevIOParameters;
};

//-----------------------------------------------------------------------------
/// @brief Represente une liste de paramètres formels
class DEVIO_KIT DevIOParameters : private DevIONonCopiable
{
	public:
		/// @brief Construit la liste des paramètres formels à partir d'un tableau de descriptions
		DevIOParameters(size_t nbDescriptions, DevIOParameterDescription descriptions[]);
		~DevIOParameters();

		const DevIOParameterFormal & operator[](int id) const;

	private:
		class Details;
		Details * m_details;
};

#endif // DevIoKitParameter_h

#ifndef DEVIOINSERTDB_H
#define DEVIOINSERTDB_H

#include <sstream>
#include <string>

namespace DevIO
{

template <class T>
class Field
{
	public:
		Field(const char * name, T value)
			: m_name( name ), m_value( value )
		{
		}

		std::string str() const
		{
			std::ostringstream oss;
			oss << m_value;
			return oss.str();
		}

	private:
		const char * m_name;
		T m_value;

	friend class InsertRequest;
};

template <>
std::string Field<unsigned char *>::str() const
{
	std::ostringstream oss;
	oss << m_value;
	std::string s = oss.str();
	std::string::size_type p = 0;
	while ( ( p = s.find( '\'', p ) ) != std::string::npos )
	{
		s.insert( p, "'" );
		p += 2;
	}
	s = "'" + s + "'";
	return s;
}

template <>
std::string Field<char *>::str() const
{
	std::ostringstream oss;
	oss << m_value;
	std::string s = oss.str();
	std::string::size_type p = 0;
	while ( ( p = s.find( '\'', p ) ) != std::string::npos )
	{
		s.insert( p, "'" );
		p += 2;
	}
	s = "'" + s + "'";
	return s;
}

template <>
std::string Field<unsigned char>::str() const
{
	std::ostringstream oss;
	oss << (unsigned int)m_value;
	return oss.str();
}

template <>
std::string Field<char>::str() const
{
	std::ostringstream oss;
	oss << (int)m_value;
	return oss.str();
}

template <class T>
Field<T> field(const char * name, T value)
{
	return Field<T>(name, value);
}

class InsertRequest
{
	public:
		InsertRequest(const std::string & table)
			: m_table( table )
			, m_firstField( true )
		{
		}

		template <class T>
		InsertRequest & operator<<( Field<T> field )
		{
			if ( m_firstField )
			{
				m_firstField = false;
			}
			else
			{
				m_columns += ", ";
				m_value += ", ";
			}

			m_columns += field.m_name;
			m_value += field.str();

			return *this;
		}

		std::string str()
		{
			std::ostringstream result;
			result	<< "INSERT INTO " << m_table
					<< " (" << m_columns << ")"
					<< " VALUES (" << m_value << ")";
			return result.str();
		}

	private:
		std::string m_table;
		bool m_firstField;
		std::string m_columns;
		std::string m_value;
};

} // namespace "DevIO"

#endif // DEVIOINSERTDB_H

#ifndef TSOFTWAREVERSION_HPP
#define TSOFTWAREVERSION_HPP

#include <boost/operators.hpp>
#include <string>
#include <vector>

// Permet de comparer les versions de type x.x.x ...
// où x represente un nombre decimal.

namespace DevIO { namespace Sincom
{

class SoftwareVersion : private boost::totally_ordered<SoftwareVersion,
						   boost::equivalent<SoftwareVersion> >
{
   public:
      typedef std::vector<unsigned int> Tokens;

      SoftwareVersion();
      explicit SoftwareVersion(const std::string & version);

      bool operator<(const SoftwareVersion & rhs) const;
      const Tokens & tokens() const;

      friend std::ostream & operator<<(std::ostream & os, const SoftwareVersion & v);

   private:
      Tokens tokens_;
};

} }

#endif // SOFTWAREVERSION_HPP

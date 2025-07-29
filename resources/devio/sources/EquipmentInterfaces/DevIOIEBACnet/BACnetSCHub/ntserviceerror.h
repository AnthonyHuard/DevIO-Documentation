#ifndef NTSERVICEERROR_HPP
#define NTSERVICEERROR_HPP

#include <ServError.h>
#include <string>

class NtServiceError : public ServNT::Error {};

class NtServiceErrorMoreThanOneService : public ServNT::ErrorMessage<NtServiceErrorMoreThanOneService, NtServiceError> {};

class NtServiceErrorSystem : public ServNT::ErrorSystem<NtServiceErrorSystem, NtServiceError> {};

class NtServiceErrorMessage : public ServNT::ErrorMessage<NtServiceErrorMessage, NtServiceError> {};

#endif //NTSERVICEERROR_HPP


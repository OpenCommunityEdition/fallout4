// The inline functions and templates of headers that the original's compiler wrote out for BSBizIntHelpers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSPlatform { struct __declspec(dllexport) BSEventLogInfo; }

#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bsplatform/bsbnetlogger.h"

template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator!=(char const *) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 40>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template bool BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::IsEmpty() const;
template unsigned __int64 BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template int BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);

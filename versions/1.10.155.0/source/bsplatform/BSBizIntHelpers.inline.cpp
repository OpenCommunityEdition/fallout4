// The inline functions and templates of headers that the original's compiler wrote out for BSBizIntHelpers.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSPlatform { struct __declspec(dllexport) BSEventLogInfo; }

#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bsplatform/bsbnetlogger.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSStringT<char, -1, ::DynamicMemoryManagementPol>::operator!=(char const *) const;
template struct EmitConversion<BSStringT<char, 40, ::FixedLengthMemoryManagementPol>, char const *>;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 40>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template bool BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::IsEmpty() const;
template unsigned __int64 BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template int BSStringT<char, 40, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);

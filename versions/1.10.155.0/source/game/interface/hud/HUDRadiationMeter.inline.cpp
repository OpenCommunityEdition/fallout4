// The inline functions and templates of headers that the original's compiler wrote out for HUDRadiationMeter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HUDComponentBase;

#include "bscore/bsstring.h"
#include "game/interface/hud/hudcomponentbase.h"

template BSStaticStringT<16>::BSStaticStringT<16>();
template BSStringT<char, 16, FixedLengthMemoryManagementPol>::BSStringT<char, 16, FixedLengthMemoryManagementPol>();
template FixedLengthMemoryManagementPol<char, 16>::FixedLengthMemoryManagementPol<char, 16>();
template BSStringT<char, 16, FixedLengthMemoryManagementPol>::~BSStringT<char, 16, FixedLengthMemoryManagementPol>();
template FixedLengthMemoryManagementPol<char, 16>::~FixedLengthMemoryManagementPol<char, 16>();
template BSStaticStringT<16> & BSStaticStringT<16>::operator=(BSStaticStringT<16> const &);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 16>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 16>::Deallocate(char *&);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 16, FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 16, FixedLengthMemoryManagementPol>::QString() const;
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 16, FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::StrCmp(char const *, bool) const;
template int BSStringT<char, 16, FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);

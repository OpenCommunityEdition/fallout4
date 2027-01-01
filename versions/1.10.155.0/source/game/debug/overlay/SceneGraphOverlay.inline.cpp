// The inline functions and templates of headers that the original's compiler wrote out for SceneGraphOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#include "bscore/bstscattertable.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::BSStringT();
template FixedLengthMemoryManagementPol<char, 72>::FixedLengthMemoryManagementPol();
template FixedLengthMemoryManagementPol<char, 2880>::FixedLengthMemoryManagementPol();
template BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::~BSStringT();
template FixedLengthMemoryManagementPol<char, 72>::~FixedLengthMemoryManagementPol();
template FixedLengthMemoryManagementPol<char, 2880>::~FixedLengthMemoryManagementPol();
template BSStringT<char, 72, ::FixedLengthMemoryManagementPol> & BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::operator=(char const *);
template struct EmitConversion<BSStringT<char, 72, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>, char const *>;
template BSStringT<char, 72, ::FixedLengthMemoryManagementPol> & BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template BSStringT<char, 2880, ::FixedLengthMemoryManagementPol> & BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 72>::Allocate(unsigned __int64, char *&);
template unsigned __int64 FixedLengthMemoryManagementPol<char, 2880>::Allocate(unsigned __int64, char *&);
template void BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 72>::Deallocate(char *&);
template void FixedLengthMemoryManagementPol<char, 2880>::Deallocate(char *&);
template void BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::Init();
template void BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::Init();
template unsigned __int64 BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template unsigned __int64 BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template char const * BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::QString() const;
template char const * BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::QString() const;
template bool BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template bool BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 72, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSStringT<char, 2880, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
#endif

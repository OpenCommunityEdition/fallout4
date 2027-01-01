// The inline functions and templates of headers that the original's compiler wrote out for NiFormArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"

template TESForm ** NiTMallocInterface<TESForm *>::Allocate(unsigned int);
template void NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::Compact();
template void NiTMallocInterface<TESForm *>::Deallocate(TESForm **);
template TESForm *const & NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::GetAt(unsigned int) const;
template TESForm ** NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::GetBase();
template unsigned int NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::GetSize() const;
template void NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::SetAt(unsigned int, TESForm *const &);
template unsigned int NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::SetAtGrow(unsigned int, TESForm *const &);
template void NiTLargeArray<TESForm *, NiTMallocInterface<TESForm *>>::SetSize(unsigned int);

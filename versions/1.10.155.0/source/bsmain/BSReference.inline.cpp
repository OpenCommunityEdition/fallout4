// The inline functions and templates of headers that the original's compiler wrote out for BSReference.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSReference;

#include "bsmain/bsreference.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template unsigned int NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::Add(NiAVObject *const &);
template NiAVObject *const & NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::GetEffectiveSize() const;
template void NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::SetAt(unsigned int, NiAVObject *const &);
template unsigned int NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::SetAtGrow(unsigned int, NiAVObject *const &);
template void NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::SetSize(unsigned int);

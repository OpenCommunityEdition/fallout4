// The inline functions and templates of headers that the original's compiler wrote out for NiBound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;

#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiBound const *const & NiTArray<NiBound const *, NiTMallocInterface<NiBound const *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiBound const *, NiTMallocInterface<NiBound const *>>::GetSize() const;

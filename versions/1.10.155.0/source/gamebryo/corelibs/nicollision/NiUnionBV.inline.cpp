// The inline functions and templates of headers that the original's compiler wrote out for NiUnionBV.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiUnionBV;

#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/niunionbv.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>(unsigned int, unsigned int);
template NiTPrimitiveArray<NiBoundingVolume *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::~NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>();
template NiTPrimitiveArray<NiBoundingVolume *>::~NiTPrimitiveArray();
template unsigned int NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::AddFirstEmpty(NiBoundingVolume *const &);
template NiBoundingVolume ** NiTMallocInterface<NiBoundingVolume *>::Allocate(unsigned int);
template void NiTMallocInterface<NiBoundingVolume *>::Deallocate(NiBoundingVolume **);
template NiBoundingVolume *const & NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::GetSize() const;
template void NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::RemoveAll();
template NiBoundingVolume * NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::RemoveAt(unsigned int);
template void NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::SetAt(unsigned int, NiBoundingVolume *const &);
template unsigned int NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::SetAtGrow(unsigned int, NiBoundingVolume *const &);
template void NiTArray<NiBoundingVolume *, NiTMallocInterface<NiBoundingVolume *>>::SetSize(unsigned int);

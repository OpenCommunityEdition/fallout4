// The inline functions and templates of headers that the original's compiler wrote out for BSPSysArrayEmitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysVolumeEmitter;

#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/nipsysvolumeemitter.h"

template NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>(unsigned int, unsigned int);
template NiTPrimitiveArray<NiPointer<NiAVObject>>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::~NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>();
template NiTPrimitiveArray<NiPointer<NiAVObject>>::~NiTPrimitiveArray();
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::Add(NiPointer<NiAVObject> const &);
template NiPointer<NiAVObject> * NiTMallocInterface<NiPointer<NiAVObject>>::Allocate(unsigned int);
template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::Compact();
template void NiTMallocInterface<NiPointer<NiAVObject>>::Deallocate(NiPointer<NiAVObject> *);
template NiPointer<NiAVObject> const & NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::GetSize() const;
template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::RemoveAll();
template NiPointer<NiAVObject> NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::RemoveAt(unsigned int);
template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::SetAt(unsigned int, NiPointer<NiAVObject> const &);
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::SetAtGrow(unsigned int, NiPointer<NiAVObject> const &);
template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>::SetSize(unsigned int);

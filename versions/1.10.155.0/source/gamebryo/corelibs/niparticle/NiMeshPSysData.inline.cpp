// The inline functions and templates of headers that the original's compiler wrote out for NiMeshPSysData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysData;
class __declspec(dllexport) NiMeshPSysData;

#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

template NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>::NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>(unsigned int, unsigned int);
template NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>::~NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>();
template NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>> *>::~NiTPrimitiveArray();
template NiTObjectArray<NiPointer<NiAVObject>> ** NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>::Allocate(unsigned int);
template void NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>::Deallocate(NiTObjectArray<NiPointer<NiAVObject>> **);
template void NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>::SetAt(unsigned int, NiTObjectArray<NiPointer<NiAVObject>> *const &);
template void NiTArray<NiTObjectArray<NiPointer<NiAVObject>> *, NiTMallocInterface<NiTObjectArray<NiPointer<NiAVObject>> *>>::SetSize(unsigned int);

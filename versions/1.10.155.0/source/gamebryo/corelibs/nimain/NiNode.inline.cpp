// The inline functions and templates of headers that the original's compiler wrote out for NiNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiNode;
class __declspec(dllexport) NiAVObject;

#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>(unsigned int, unsigned int);
template NiTObjectArray<NiPointer<NiAVObject>>::NiTObjectArray(unsigned int, unsigned int);
template NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::~NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>();
template NiTObjectArray<NiPointer<NiAVObject>>::~NiTObjectArray();
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::Add(NiPointer<NiAVObject> const &);
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::AddFirstEmpty(NiPointer<NiAVObject> const &);
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::InsertAt(unsigned int, NiPointer<NiAVObject> const &);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::RemoveAll();
template NiPointer<NiAVObject> NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::RemoveAt(unsigned int);
template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetAt(unsigned int, NiPointer<NiAVObject> const &);
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::SetAtGrow(unsigned int, NiPointer<NiAVObject> const &);

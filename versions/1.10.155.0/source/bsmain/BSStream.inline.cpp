// The inline functions and templates of headers that the original's compiler wrote out for BSStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNodeReferences;
class __declspec(dllexport) BSReference;
#ifdef BETAVERSION
class __declspec(dllexport) NiStream;
#endif

#include "bscore/bstscattertable.h"
#include "bsmain/bsreference.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#endif

template BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr>::BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr>();
template NiPointer<BSReference>::NiPointer<BSReference>();
template NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<NiAVObject *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiPointer<BSReference>::~NiPointer<BSReference>();
template NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::~NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>();
template NiTPrimitiveArray<NiAVObject *>::~NiTPrimitiveArray<NiAVObject *>();
template BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr> const & BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr>::operator=(NiBinaryStream *);
template NiPointer<BSNodeReferences> & NiPointer<BSNodeReferences>::operator=(BSNodeReferences *);
template NiPointer<BSReference> & NiPointer<BSReference>::operator=(BSReference *);
template BSNodeReferences * NiPointer<BSNodeReferences>::operator->() const;
template NiBinaryStream * BSTSmartPointerAutoPtr<NiBinaryStream>::Acquire(NiBinaryStream *&);
template BSNodeReferences * NiPointer<BSNodeReferences>::Acquire(BSNodeReferences *);
template BSReference * NiPointer<BSReference>::Acquire(BSReference *);
template NiAVObject ** NiTMallocInterface<NiAVObject *>::Allocate(unsigned int);
template void NiTMallocInterface<NiAVObject *>::Deallocate(NiAVObject **);
template unsigned int BSTScatterTableDefaultHashPolicy<char const *>::Hash(char const *const &) const;
template void NiPointer<BSReference>::Release(BSReference *);
template void NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::RemoveAll();

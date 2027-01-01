// The inline functions and templates of headers that the original's compiler wrote out for BSStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNodeReferences;
class __declspec(dllexport) BSReference;
class __declspec(dllexport) BSStream;
#ifdef BETAVERSION
class __declspec(dllexport) NiStream;
#endif

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsreference.h"
#include "bsmain/bsstream.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *, unsigned int, char const *const &, BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::AlwaysMatchExtractValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::GetAt<NiObjectNET *>(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> const *, unsigned int, char const *const &, NiObjectNET *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::NoOpPreviousValueFunctor>(char const *const &, NiObjectNET *const &, BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::NoOpPreviousValueFunctor &);
template BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::BSTSmartPointer();
template NiPointer<BSReference>::NiPointer();
template NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<NiAVObject *>::NiTPrimitiveArray(unsigned int, unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(NiObjectNET **);
template NiPointer<BSReference>::~NiPointer();
template NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::~NiTArray();
template NiTPrimitiveArray<NiAVObject *>::~NiTPrimitiveArray();
template BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr> const & BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::operator=(NiBinaryStream *);
template NiPointer<BSNodeReferences> & NiPointer<BSNodeReferences>::operator=(BSNodeReferences *);
template NiPointer<BSReference> & NiPointer<BSReference>::operator=(BSReference *);
template void BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::NoOpPreviousValueFunctor::operator=(NiObjectNET *const &);
template struct EmitConversion<NiPointer<BSNodeReferences>, BSNodeReferences *>;
template struct EmitConversion<NiPointer<BSReference>, BSReference *>;
template BSNodeReferences * NiPointer<BSNodeReferences>::operator->() const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(char const *const &, NiObjectNET *const &) const;
template NiBinaryStream * BSTSmartPointerAutoPtr<NiBinaryStream>::Acquire(NiBinaryStream *&);
template BSNodeReferences * NiPointer<BSNodeReferences>::Acquire(BSNodeReferences *);
template BSReference * NiPointer<BSReference>::Acquire(BSReference *);
template BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>::Allocate(unsigned int) const;
template NiAVObject ** NiTMallocInterface<NiAVObject *>::Allocate(unsigned int);
template struct Emit<unsigned long (*)(const char *, const char *, const char *, char *, unsigned long, const char *), &BSGetPrivateProfileString>;
template void NiTMallocInterface<NiAVObject *>::Deallocate(NiAVObject **);
template bool BSTHashMapBase<BSTHashMapTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::MPol<char const *, NiObjectNET *>>>::GetAt(char const *const &, NiObjectNET *&) const;
template BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> const * BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::GetAt(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> const *, unsigned int, char const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::GetAtImpl(char const *const &, NiObjectNET *&) const;
template BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> * BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::GetNewEntry(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *);
template unsigned int BSTScatterTableDefaultHashPolicy<char const *>::Hash(char const *const &) const;
template BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> * BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::HashToEntry(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *, unsigned int);
template BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> const * BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::HashToEntry(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::InitializeTable(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *);
template void BSTScatterTableBase<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::Rehash();
template void NiPointer<BSReference>::Release(BSReference *);
template void NiTArray<NiAVObject *, NiTMallocInterface<NiAVObject *>>::RemoveAll();
template bool BSTHashMapBase<BSTHashMapTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::MPol<char const *, NiObjectNET *>>>::RemoveAt(char const *const &, NiObjectNET *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::RemoveAt(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *, unsigned int, char const *const &, NiObjectNET *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::RemoveAtImpl(char const *const &, NiObjectNET *&);
template bool BSTHashMapBase<BSTHashMapTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::MPol<char const *, NiObjectNET *>>>::SetAt(char const *const &, NiObjectNET *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::SetAt(BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *, unsigned int, BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::SetAtImpl(char const *const &, NiObjectNET *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol, BSTScatterTableDefaultHashPolicy<char const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<char const *, NiObjectNET *, BSStreamObjectRefMap::KVSPol>::SetValue(NiObjectNET *);
template void BSStreamObjectRefMap::KVSPol<char const *, NiObjectNET *>::SetValue(NiObjectNET *);

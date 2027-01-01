// The inline functions and templates of headers that the original's compiler wrote out for TESFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFile;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSSystemFile;
class __declspec(dllexport) NiBinaryStream;
class __declspec(dllexport) MemoryManager;

#include <windows.h>
#include "bscore/bssimplelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<ENUM_FORM_ID>(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, ENUM_FORM_ID &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, ENUM_FORM_ID const &)>(void (&)(unsigned int const &, ENUM_FORM_ID const &), bool);
template BSSimpleList<char *>::BSSimpleList(char *const &);
template BSSimpleList<char *>::BSSimpleList<char *>();
template BSSimpleList<_ULARGE_INTEGER *>::BSSimpleList(_ULARGE_INTEGER *const &);
template BSSimpleList<_ULARGE_INTEGER *>::BSSimpleList<_ULARGE_INTEGER *>();
template BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>::BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>();
template BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable>::BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>();
template BSTScatterTable<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::BSTScatterTableDefaultKVStorage(unsigned int const &, ENUM_FORM_ID const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSFile::PageCache *);
template BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>();
template NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::NiTArray(unsigned int, unsigned int);
template NiTPrimitiveArray<unsigned int>::NiTPrimitiveArray(unsigned int, unsigned int);
template BSSimpleList<char *>::~BSSimpleList<char *>();
template BSSimpleList<_ULARGE_INTEGER *>::~BSSimpleList<_ULARGE_INTEGER *>();
template BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>::~BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>();
template BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>();
template BSTScatterTable<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>();
template NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::~NiTArray<unsigned int, NiTMallocInterface<unsigned int>>();
template NiTPrimitiveArray<unsigned int>::~NiTPrimitiveArray<unsigned int>();
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, ENUM_FORM_ID const &) const;
template BSFile::PageCache * BSTSmartPointerIntrusiveRefCount<BSFile::PageCache>::Acquire(BSFile::PageCache *);
template void BSSimpleList<char *>::AddTail(char *const &, BSSimpleList<char *> * (*)(char *, void *), void *);
template void BSSimpleList<_ULARGE_INTEGER *>::AddTail(_ULARGE_INTEGER *const &, BSSimpleList<_ULARGE_INTEGER *> * (*)(_ULARGE_INTEGER *, void *), void *);
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template unsigned int * NiTMallocInterface<unsigned int>::Allocate(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, unsigned int const &, ENUM_FORM_ID const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *) const;
template void NiTMallocInterface<unsigned int>::Deallocate(unsigned int *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::GetAt(unsigned int const &, ENUM_FORM_ID &) const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template unsigned int const & NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, ENUM_FORM_ID &) const;
template _ULARGE_INTEGER *const & BSSimpleList<_ULARGE_INTEGER *>::GetItem() const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<_ULARGE_INTEGER *> * BSSimpleList<_ULARGE_INTEGER *>::GetNext() const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *);
template bool BSSimpleList<_ULARGE_INTEGER *>::IsEmpty() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, ENUM_FORM_ID const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template ENUM_FORM_ID const & BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::QValue() const;
template ENUM_FORM_ID const & BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSFile::PageCache>::Release(BSFile::PageCache *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::SetAt(unsigned int const &, ENUM_FORM_ID const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage> *);
template void NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetAt(unsigned int, unsigned int const &);
template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetAtGrow(unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, ENUM_FORM_ID const &);
template void NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::SetValue(ENUM_FORM_ID const &);
template void BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, BSTScatterTableDefaultKVStorage>::SetValue(ENUM_FORM_ID const &);

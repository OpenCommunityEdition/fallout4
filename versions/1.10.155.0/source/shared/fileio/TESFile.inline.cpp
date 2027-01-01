// The inline functions and templates of headers that the original's compiler wrote out for TESFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) Info; }
class __declspec(dllexport) TESFile;
class __declspec(dllexport) BSFile;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BSSystemFile;
namespace BSResource { class __declspec(dllexport) Location; }
class __declspec(dllexport) FileFinder;
class __declspec(dllexport) NiBinaryStream;
class __declspec(dllexport) MemoryManager;

#include <windows.h>
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystem/filefinder.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::ConstructItems<TESFile::InteriorCellOffsetDataStruct const &>(unsigned int, unsigned int, TESFile::InteriorCellOffsetDataStruct const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESFile *>(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, TESFile *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<ENUM_FORM_ID>(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, ENUM_FORM_ID &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, TESFile *const &)>(void (&)(unsigned int const &, TESFile *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, ENUM_FORM_ID const &)>(void (&)(unsigned int const &, ENUM_FORM_ID const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, TESFile *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, ENUM_FORM_ID const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, TESFile *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, ENUM_FORM_ID const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSSimpleList<char *>::BSSimpleList(char *const &);
template BSSimpleList<char *>::BSSimpleList();
template BSSimpleList<_ULARGE_INTEGER *>::BSSimpleList(_ULARGE_INTEGER *const &);
template BSSimpleList<_ULARGE_INTEGER *>::BSSimpleList();
template BSSimpleList<FORM_GROUP *>::BSSimpleList(FORM_GROUP *const &);
template BSSimpleList<FORM_GROUP *>::BSSimpleList();
template BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<unsigned int, TESFile *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, TESFile *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<unsigned int, ENUM_FORM_ID, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned int, TESFile *>::BSTScatterTableDefaultKVStorage(unsigned int const &, TESFile *const &);
template BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::BSTScatterTableDefaultKVStorage(unsigned int const &, ENUM_FORM_ID const &);
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, TESFile *const &);
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, ENUM_FORM_ID const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonExplicit<TESPageCache>::BSTSingletonExplicit();
template BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSFile::PageCache *);
template BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::NiTArray(unsigned int, unsigned int);
template NiTMap<unsigned int, TESFile *>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::NiTMapBase(unsigned int);
template NiTPrimitiveArray<unsigned int>::NiTPrimitiveArray(unsigned int, unsigned int);
template BSSimpleList<char *>::~BSSimpleList();
template BSSimpleList<_ULARGE_INTEGER *>::~BSSimpleList();
template BSSimpleList<FORM_GROUP *>::~BSSimpleList();
template BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<unsigned int, TESFile *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, TESFile *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<unsigned int, ENUM_FORM_ID, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonExplicit<TESPageCache>::~BSTSingletonExplicit();
template BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::~NiTArray();
template NiTMap<unsigned int, TESFile *>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::~NiTMapBase();
template NiTPrimitiveArray<unsigned int>::~NiTPrimitiveArray();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(TESFile *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(ENUM_FORM_ID const &);
template TESFile::InteriorCellOffsetDataStruct & BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::operator[](unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(unsigned int const &, ENUM_FORM_ID const &) const;
template BSFile::PageCache * BSTSmartPointerIntrusiveRefCount<BSFile::PageCache>::Acquire(BSFile::PageCache *);
template unsigned int BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::Add(TESFile::InteriorCellOffsetDataStruct const &);
template void BSSimpleList<FORM_GROUP *>::AddHead(FORM_GROUP *const &, BSSimpleList<FORM_GROUP *> * (*)(FORM_GROUP *, void *), void *);
template void BSSimpleList<char *>::AddTail(char *const &, BSSimpleList<char *> * (*)(char *, void *), void *);
template void BSSimpleList<_ULARGE_INTEGER *>::AddTail(_ULARGE_INTEGER *const &, BSSimpleList<_ULARGE_INTEGER *> * (*)(_ULARGE_INTEGER *, void *), void *);
template unsigned int BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void * DFALL<NiTMapItem<unsigned int, TESFile *>>::Allocate();
template unsigned int * NiTMallocInterface<unsigned int>::Allocate(unsigned int);
template void BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::ClearValue(NiTMapItem<unsigned int, TESFile *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, TESFile *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, ENUM_FORM_ID const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *) const;
template void DFALL<NiTMapItem<unsigned int, TESFile *>>::Deallocate(void *);
template void NiTMallocInterface<unsigned int>::Deallocate(unsigned int *);
template void NiTMap<unsigned int, TESFile *>::DeleteItem(NiTMapItem<unsigned int, TESFile *> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template TESFile::InteriorCellOffsetDataStruct const & BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::GetAt(unsigned int const &, TESFile *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::GetAt(unsigned int const &, ENUM_FORM_ID &) const;
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template unsigned int const & NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::GetAt(unsigned int) const;
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::GetAt(unsigned int, TESFile *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, TESFile *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, ENUM_FORM_ID &) const;
template void * NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::GetFirstPos() const;
template _ULARGE_INTEGER *const & BSSimpleList<_ULARGE_INTEGER *>::GetItem() const;
template FORM_GROUP *const & BSSimpleList<FORM_GROUP *>::GetItem() const;
template struct Emit<BSSimpleList<_ULARGE_INTEGER *> * (TESFile::*)(), &TESFile::GetMasterDataList>;
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *);
template BSSimpleList<_ULARGE_INTEGER *> * BSSimpleList<_ULARGE_INTEGER *>::GetNext() const;
template BSSimpleList<FORM_GROUP *> * BSSimpleList<FORM_GROUP *>::GetNext() const;
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::GetNext(void *&, unsigned int &, TESFile *&) const;
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *);
template bool BSSimpleList<_ULARGE_INTEGER *>::IsEmpty() const;
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::IsKeysEqual(unsigned int, unsigned int) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::KeyToHashIndex(unsigned int) const;
template NiTMapItem<unsigned int, TESFile *> * NiTMap<unsigned int, TESFile *>::NewItem();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, TESFile *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, ENUM_FORM_ID const &);
template bool BSTSingletonExplicit<TESPageCache>::QInitialized();
template TESPageCache & BSTSingletonExplicit<TESPageCache>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, TESFile *>::QKey() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template TESFile *const & BSTScatterTableDefaultKVStorage<unsigned int, TESFile *>::QValue() const;
template ENUM_FORM_ID const & BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::QValue() const;
template TESFile *const & BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template ENUM_FORM_ID const & BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESPageCache *& BSTSingletonExplicit<TESPageCache>::QinstancePtr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSFile::PageCache>::Release(BSFile::PageCache *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::Remove(unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::RemoveAll();
template bool NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::RemoveAt(unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(unsigned int const &);
template bool BSTArray<TESFile::InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, TESFile *, BSTDefaultScatterTable<unsigned int, TESFile *>>>::SetAt(unsigned int const &, TESFile *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, ENUM_FORM_ID, BSTDefaultScatterTable<unsigned int, ENUM_FORM_ID>>>::SetAt(unsigned int const &, ENUM_FORM_ID const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage> *);
template void NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetAt(unsigned int, unsigned int const &);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::SetAt(unsigned int, TESFile *);
template unsigned int NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetAtGrow(unsigned int, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, TESFile *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, ENUM_FORM_ID const &);
template void NiTArray<unsigned int, NiTMallocInterface<unsigned int>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, TESFile *>::SetValue(TESFile *const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, ENUM_FORM_ID>::SetValue(ENUM_FORM_ID const &);
template void BSTScatterTableEntry<unsigned int, TESFile *, ::BSTScatterTableDefaultKVStorage>::SetValue(TESFile *const &);
template void BSTScatterTableEntry<unsigned int, ENUM_FORM_ID, ::BSTScatterTableDefaultKVStorage>::SetValue(ENUM_FORM_ID const &);
template void NiTMapBase<DFALL<NiTMapItem<unsigned int, TESFile *>>, unsigned int, TESFile *>::SetValue(NiTMapItem<unsigned int, TESFile *> *, unsigned int, TESFile *);
template struct Emit<void * (*)(void *, unsigned __int64), &ourRealloc>;

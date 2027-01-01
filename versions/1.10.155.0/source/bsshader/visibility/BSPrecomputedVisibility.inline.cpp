// The inline functions and templates of headers that the original's compiler wrote out for BSPrecomputedVisibility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BitBuffer;
namespace Umbra { struct __declspec(dllexport) Frustum; }
namespace BSPrecomputedVisibility { class __declspec(dllexport) TomeCollection; }
namespace BSPrecomputedVisibility { class __declspec(dllexport) CellVisibilityData; }
class __declspec(dllexport) IOTask;
namespace Umbra { class __declspec(dllexport) OcclusionBuffer; }
#ifdef BETAVERSION
namespace Umbra { class __declspec(dllexport) DebugRenderer; }
#endif

#include <new>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsmain/iomanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bspreculledobjects.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bsshader/visibility/bsprecomputedvisibility.local.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/umbra/interface/runtime/umbraquery.hpp"
#include "sdk/umbra/interface/runtime/umbratome.hpp"
#include "sdk/umbra/interface/umbradefs.hpp"
#ifdef BETAVERSION
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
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

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int AddUnique<Umbra::Tome const *, BSScrapArrayAllocator>(BSTArray<Umbra::Tome const *, BSScrapArrayAllocator> &, Umbra::Tome const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, unsigned int, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::ConstructItems<Umbra::Tome const *const &>(unsigned int, unsigned int, Umbra::Tome const *const &);
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::ConstructItems<BSPrecomputedVisibility::CellVisibilityDataRecord const &>(unsigned int, unsigned int, BSPrecomputedVisibility::CellVisibilityDataRecord const &);
template void BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::ConstructItems<BSPreCulledObjects::ObjectRecord const &>(unsigned int, unsigned int, BSPreCulledObjects::ObjectRecord const &);
template void BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::ConstructItems<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate const &>(unsigned int, unsigned int, BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate const &);
template void BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::ConstructItems<Umbra::Vector3 const &>(unsigned int, unsigned int, Umbra::Vector3 const &);
template void BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::ConstructItems<Umbra::Vector3 const &>(unsigned int, unsigned int, Umbra::Vector3 const &);
template unsigned int Find<Umbra::Tome const *, ArrayEqualFunctor<Umbra::Tome const *, Umbra::Tome const *>, BSScrapArrayAllocator, Umbra::Tome const *>(BSTArray<Umbra::Tome const *, BSScrapArrayAllocator> const &, Umbra::Tome const *const &, unsigned int, ArrayEqualFunctor<Umbra::Tome const *, Umbra::Tome const *> const &);
template unsigned int Find<Umbra::Tome const *, BSScrapArrayAllocator, Umbra::Tome const *>(BSTArray<Umbra::Tome const *, BSScrapArrayAllocator> const &, Umbra::Tome const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<NiAVObject *>(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *, unsigned int, NiAVObject *const &, NiAVObject *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (NiAVObject *const &, NiAVObject *const &)>(void (&)(NiAVObject *const &, NiAVObject *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, unsigned int, NiAVObject *const &, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(NiAVObject *const &, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<Umbra::Tome const *>::BSScrapArray();
template BSScrapArray<Umbra::Vector3>::BSScrapArray(unsigned int);
template BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::BSTArrayConstIterator(BSPrecomputedVisibility::CellVisibilityDataRecord const *);
template BSTArrayConstIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::BSTArrayConstIterator(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate const *);
template BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::BSTArrayIterator(BSPrecomputedVisibility::CellVisibilityDataRecord *);
template BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::BSTArrayIterator(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate *);
template BSTScatterTable<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, NiAVObject *const &, NiAVObject *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTSet<NiAVObject *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<NiAVObject *, NiAVObject *>::BSTSetKeyValuePolicy(NiAVObject *const &, NiAVObject *const &);
template BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPrecomputedVisibility::TomeCollection *);
template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::NiPointer();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *);
#endif
template BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::Page::Page(BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::Page **&);
template BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::~BSTArrayIterator();
template BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::~BSTArrayIterator();
template BSTScatterTable<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<NiAVObject *, NiAVObject *>::~BSTSetKeyValuePolicy();
template BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::~NiPointer();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPrecomputedVisibility::TomeCollection *);
template NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask> & NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::operator=(BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(NiAVObject *const &);
template bool BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPrecomputedVisibility::TomeCollection const *) const;
template bool BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::operator!=(BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> const &) const;
template bool BSTArrayConstIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::operator!=(BSTArrayConstIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate> const &) const;
template bool BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPrecomputedVisibility::TomeCollection const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template Umbra::Tome const *& BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::operator[](unsigned int);
template Umbra::Tome const *const & BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSPrecomputedVisibility::CellVisibilityDataRecord & BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPrecomputedVisibility::CellVisibilityDataRecord const & BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Umbra::Vector3 & BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>, BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask *>;
template BSPrecomputedVisibility::TomeCollection * BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask * NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::operator->() const;
template BSPrecomputedVisibility::CellVisibilityDataRecord const & BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::operator*() const;
template BSPrecomputedVisibility::CellVisibilityDataRecord & BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::operator*() const;
template BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate & BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::operator*() const;
template BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> & BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::operator++();
template BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> & BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord>::operator++();
template BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate> & BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<Umbra::Tome const *, Umbra::Tome const *>::operator()(Umbra::Tome const *const &, Umbra::Tome const *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(NiAVObject *const &, NiAVObject *const &) const;
template BSPrecomputedVisibility::TomeCollection * BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::TomeCollection>::Acquire(BSPrecomputedVisibility::TomeCollection *);
template BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask * NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::Acquire(BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask *);
template unsigned int BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::Add(Umbra::Tome const *const &);
template unsigned int BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::Add(BSPrecomputedVisibility::CellVisibilityDataRecord const &);
template unsigned int BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::Add(BSPreCulledObjects::ObjectRecord const &);
template unsigned int BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::Add(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate const &);
template unsigned int BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::Add(Umbra::Vector3 const &);
template unsigned int BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::Add(Umbra::Vector3 const &);
template unsigned int BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::Add(BSPreCulledObjects::ObjectRecord const &);
template bool BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(NiAVObject *const &);
template unsigned int BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::Clear(bool);
template void BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, NiAVObject *const &, NiAVObject *const &);
template BSPrecomputedVisibility::MultiCellVisibilityData * BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *) const;
template void BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>::Destroy(BSPrecomputedVisibility::MultiCellVisibilityData *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *);
template void BSTArray<Umbra::Tome const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *, unsigned int, NiAVObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(NiAVObject *const &, NiAVObject *&) const;
template bool BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(NiAVObject *const &) const;
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *);
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::InitSDM();
template bool BSTArray<Umbra::Vector3, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *);
template void BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>>>::KillSDM();
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(NiAVObject *const &, NiAVObject *const &);
template char const * BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::PageEnd(BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::Page const *);
template unsigned int BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData>::QBuffer();
template struct Emit<unsigned int (BSFadeNode::FlattenedGeometryData::*)() const, &BSFadeNode::FlattenedGeometryData::QFlags>;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>::QKey() const;
template NiAVObject *const & BSTSetKeyValuePolicy<NiAVObject *, NiAVObject *>::QKey() const;
template unsigned int BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::QSize() const;
template unsigned int BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>::QValue() const;
template NiAVObject *const & BSTSetKeyValuePolicy<NiAVObject *, NiAVObject *>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::TomeCollection>::Release(BSPrecomputedVisibility::TomeCollection *);
template void NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::Release(BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, unsigned int, NiAVObject *const &);
template bool BSTSetBase<BSTSetTraits<NiAVObject *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(NiAVObject *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(NiAVObject *const &);
template void * BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>::Reserve();
template bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(NiAVObject *const &, NiAVObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>::SetValue(NiAVObject *const &);
template void BSTSetKeyValuePolicy<NiAVObject *, NiAVObject *>::SetValue(NiAVObject *const &);
template BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate> BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSPrecomputedVisibility::CellVisibilityDataRecord> BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate> BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>::end();
template BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask * NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::getPtr() const;

#ifdef BETAVERSION
template bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::CopyTo<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>(BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator> &) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<NiAVObject *, NiAVObject *, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::~BSTArray();
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask(); }
#pragma inline_depth()

// The inline functions and templates of headers that the original's compiler wrote out for BSDynamicNavmesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshObstacleManager;
struct __declspec(dllexport) BSNavmeshTriangle;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfo.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=<NavMesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int AddUnique<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::ConstructItems<NavMeshInfo *const &>(unsigned int, unsigned int, NavMeshInfo *const &);
template void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::ConstructItems<DynamicNavmesh::BuildThread::InjectedNavmeshRecord const &>(unsigned int, unsigned int, DynamicNavmesh::BuildThread::InjectedNavmeshRecord const &);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::ConstructItems<DynamicNavmesh::BuildThread::NavmeshReplacementRecord const &>(unsigned int, unsigned int, DynamicNavmesh::BuildThread::NavmeshReplacementRecord const &);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::ConstructItems<DynamicNavmesh::OperationRecord const &>(unsigned int, unsigned int, DynamicNavmesh::OperationRecord const &);
template bool BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::CopyTo<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>(BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> &) const;
template bool BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::CopyTo<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>, BSScrapArrayAllocator, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned short>(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, unsigned short &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned short const &, unsigned short const &)>(void (&)(unsigned short const &, unsigned short const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, unsigned short const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSScrapArray<DynamicNavmesh::NavmeshPartition>::BSScrapArray();
template BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::BSTArray();
template BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::BSTArray(BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<NavMeshInfo *>::BSTArrayConstIterator(NavMeshInfo *const *);
template BSTArrayConstIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::BSTArrayConstIterator(DynamicNavmesh::BuildThread::InjectedNavmeshRecord const *);
template BSTArrayConstIterator<DynamicNavmesh::NavmeshPartition>::BSTArrayConstIterator(DynamicNavmesh::NavmeshPartition const *);
template BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::BSTArrayConstIterator(DynamicNavmesh::BuildThread::NavmeshReplacementRecord const *);
template BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::BSTArrayConstIterator(BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> const &);
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::BSTArrayConstIterator(DynamicNavmesh::OperationRecord const *);
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::BSTArrayConstIterator(BSTArrayConstIterator<DynamicNavmesh::OperationRecord> const &);
template BSTArrayConstIterator<DynamicNavmesh::PrecutActivationRecord>::BSTArrayConstIterator(DynamicNavmesh::PrecutActivationRecord const *);
template BSTArrayIterator<NavMeshInfo *>::BSTArrayIterator(NavMeshInfo **);
template BSTArrayIterator<BSFastNavmeshEdgeHandle>::BSTArrayIterator(BSFastNavmeshEdgeHandle *);
template BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::BSTArrayIterator(DynamicNavmesh::BuildThread::InjectedNavmeshRecord *);
template BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::BSTArrayIterator(DynamicNavmesh::NavmeshPartition *);
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::BSTArrayIterator(DynamicNavmesh::BuildThread::NavmeshReplacementRecord *);
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::BSTArrayIterator(BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> const &);
template BSTArrayIterator<DynamicNavmesh::OperationRecord>::BSTArrayIterator(DynamicNavmesh::OperationRecord *);
template BSTArrayIterator<DynamicNavmesh::OperationRecord>::BSTArrayIterator(BSTArrayIterator<DynamicNavmesh::OperationRecord> const &);
template BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::BSTArrayIterator(DynamicNavmesh::PrecutActivationRecord *);
template BSTDefaultScrapScatterTable<unsigned short, unsigned short>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScrapScatterTable<unsigned short, unsigned short>>>::BSTHashMapBase();
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned short, unsigned short>::BSTScrapHashMap();
template BSTSingletonSDM<DynamicNavmesh, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(DynamicNavmesh::BuildTask *);
template BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> *, BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NavMeshInfo *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DynamicNavmesh::NavmeshPartition>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::~BSTArrayConstIterator();
template BSTArrayConstIterator<DynamicNavmesh::PrecutActivationRecord>::~BSTArrayConstIterator();
template BSTArrayIterator<NavMeshInfo *>::~BSTArrayIterator();
template BSTArrayIterator<BSFastNavmeshEdgeHandle>::~BSTArrayIterator();
template BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::~BSTArrayIterator();
template BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::~BSTArrayIterator();
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::~BSTArrayIterator();
template BSTArrayIterator<DynamicNavmesh::OperationRecord>::~BSTArrayIterator();
template BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<unsigned short, unsigned short>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScrapScatterTable<unsigned short, unsigned short>>>::~BSTHashMapBase();
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned short, unsigned short>::~BSTScrapHashMap();
template BSTSingletonSDM<DynamicNavmesh, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> const & BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator=(BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> const &);
template BSTArrayIterator<DynamicNavmesh::OperationRecord> const & BSTArrayIterator<DynamicNavmesh::OperationRecord>::operator=(BSTArrayIterator<DynamicNavmesh::OperationRecord> const &);
template BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::operator=(DynamicNavmesh::BuildTask *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned short const &);
template bool BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<NavMeshInfo *>::operator!=(BSTArrayConstIterator<NavMeshInfo *> const &) const;
template bool BSTArrayConstIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator!=(BSTArrayConstIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord> const &) const;
template bool BSTArrayConstIterator<DynamicNavmesh::NavmeshPartition>::operator!=(BSTArrayConstIterator<DynamicNavmesh::NavmeshPartition> const &) const;
template bool BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator!=(BSTArrayConstIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> const &) const;
template bool BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator!=(BSTArrayConstIterator<DynamicNavmesh::OperationRecord> const &) const;
template bool BSTArrayConstIterator<DynamicNavmesh::PrecutActivationRecord>::operator!=(BSTArrayConstIterator<DynamicNavmesh::PrecutActivationRecord> const &) const;
template bool BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template DynamicNavmesh::NavmeshPartition & BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::operator[](unsigned int);
template DynamicNavmesh::BuildThread::NavmeshReplacementRecord & BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template DynamicNavmesh::OperationRecord & BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template DynamicNavmesh::PrecutActivationRecord & BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template DynamicNavmesh::BuildTask * BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template DynamicNavmesh::OperationRecord const & BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator*() const;
template NiPointer<BSNavmeshObstacleData> const & BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>>::operator*() const;
template NavMeshInfo *& BSTArrayIterator<NavMeshInfo *>::operator*() const;
template BSFastNavmeshEdgeHandle & BSTArrayIterator<BSFastNavmeshEdgeHandle>::operator*() const;
template DynamicNavmesh::BuildThread::InjectedNavmeshRecord & BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator*() const;
template DynamicNavmesh::NavmeshPartition & BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::operator*() const;
template DynamicNavmesh::BuildThread::NavmeshReplacementRecord & BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator*() const;
template DynamicNavmesh::OperationRecord & BSTArrayIterator<DynamicNavmesh::OperationRecord>::operator*() const;
template DynamicNavmesh::PrecutActivationRecord & BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::operator*() const;
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> & BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord> & BSTArrayConstIterator<DynamicNavmesh::OperationRecord>::operator++();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>> & BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>>::operator++();
template BSTArrayIterator<NavMeshInfo *> & BSTArrayIterator<NavMeshInfo *>::operator++();
template BSTArrayIterator<BSFastNavmeshEdgeHandle> & BSTArrayIterator<BSFastNavmeshEdgeHandle>::operator++();
template BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord> & BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord>::operator++();
template BSTArrayIterator<DynamicNavmesh::NavmeshPartition> & BSTArrayIterator<DynamicNavmesh::NavmeshPartition>::operator++();
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> & BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>::operator++();
template BSTArrayIterator<DynamicNavmesh::OperationRecord> & BSTArrayIterator<DynamicNavmesh::OperationRecord>::operator++();
template BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord> & BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord>::operator++();
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template DynamicNavmesh::BuildTask * BSTSmartPointerIntrusiveRefCount<DynamicNavmesh::BuildTask>::Acquire(DynamicNavmesh::BuildTask *);
template unsigned int BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::Add(NavMeshInfo *const &);
template unsigned int BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::Add(DynamicNavmesh::BuildThread::InjectedNavmeshRecord const &);
template unsigned int BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::Add(DynamicNavmesh::BuildThread::NavmeshReplacementRecord const &);
template unsigned int BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Add(DynamicNavmesh::OperationRecord const &);
template unsigned int BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScrapScatterTable<unsigned short, unsigned short>>>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, unsigned short const &);
template struct Emit<bool (BSNavmeshMath::AxisAlignedBoundingBox::*)(const NiPoint3 &) const, &BSNavmeshMath::AxisAlignedBoundingBox::Contains>;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScrapScatterTable<unsigned short, unsigned short>>>::GetAt(unsigned short const &, unsigned short &) const;
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned short const &, unsigned short &) const;
template unsigned int BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>);
template unsigned int BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<DynamicNavmesh::OperationRecord>);
template NiPointer<BSNavmeshObstacleData> & BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template DynamicNavmesh::BuildTask * BSTSmartPointer<DynamicNavmesh::BuildTask, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template NavMesh * BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<const BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> & (BSNavmesh::*)() const, &BSNavmesh::GetVertexArray>;
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned short const &, unsigned short const &);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<const BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> & (DynamicNavmesh::*)() const, &DynamicNavmesh::QActivePrecuts>;
template unsigned int BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<DynamicNavmesh::BuildTask>::Release(DynamicNavmesh::BuildTask *);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>);
template BSTArrayIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<DynamicNavmesh::OperationRecord>);
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord>);
template void BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<DynamicNavmesh::OperationRecord>);
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template bool BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, unsigned short, BSTDefaultScrapScatterTable<unsigned short, unsigned short>>>::SetAt(unsigned short const &, unsigned short const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, unsigned short const &);
template bool BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::Swap(BSTArray<unsigned int, BSTArrayHeapAllocator> &);
template void BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::Swap(BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator> &);
template BSTArrayIterator<NavMeshInfo *> BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord> BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<DynamicNavmesh::NavmeshPartition> BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord> BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>> BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<NavMeshInfo *> BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::end();
template BSTArrayIterator<DynamicNavmesh::BuildThread::InjectedNavmeshRecord> BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<DynamicNavmesh::NavmeshPartition> BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>::end();
template BSTArrayIterator<DynamicNavmesh::BuildThread::NavmeshReplacementRecord> BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<DynamicNavmesh::OperationRecord> BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<DynamicNavmesh::PrecutActivationRecord> BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>> BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template bool BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::AppendTo<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>(BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> &) const;
#endif

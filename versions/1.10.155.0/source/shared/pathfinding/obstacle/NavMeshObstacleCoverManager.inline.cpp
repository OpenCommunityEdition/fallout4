// The inline functions and templates of headers that the original's compiler wrote out for NavMeshObstacleCoverManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSNavmeshCoverEdge;
class __declspec(dllexport) BSPathingStreamRead;
class __declspec(dllexport) PathingStreamMasterFileRead;
class __declspec(dllexport) BSNavmeshObstacleCoverData;
#ifdef BETAVERSION
class __declspec(dllexport) BSNavmeshReferenceObstacleArray;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bspathingstream.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/obstacle/navmeshobstaclecovermanager.h"
#include "shared/pathfinding/pathing/pathingstreammasterfile.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::Add<BSNavmeshObstacleCoverData *>(BSNavmeshObstacleCoverData *);
template void BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshObstacleCoverData *>(unsigned int, unsigned int, BSNavmeshObstacleCoverData *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<BSNavmeshObstacleCoverDataArray>>(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &)>(void (&)(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &), bool);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::BSTArrayRefCounted();
template BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::BSTScatterTableDefaultKVStorage(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<NavMeshObstacleCoverManager>::BSTSingletonImplicit();
template NiPointer<BSNavmeshObstacleCoverData>::NiPointer(NiPointer<BSNavmeshObstacleCoverData> const &);
template NiPointer<BSNavmeshObstacleCoverData>::NiPointer(BSNavmeshObstacleCoverData *);
template NiPointer<BSNavmeshObstacleCoverDataArray>::NiPointer(NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template NiPointer<BSNavmeshObstacleCoverDataArray>::NiPointer(BSNavmeshObstacleCoverDataArray *);
template NiPointer<BSNavmeshObstacleCoverDataArray>::NiPointer();
template BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<NavMeshObstacleCoverManager>::~BSTSingletonImplicit();
template NiPointer<BSNavmeshObstacleCoverData>::~NiPointer();
template NiPointer<BSNavmeshObstacleCoverDataArray>::~NiPointer();
template NiPointer<BSNavmeshObstacleCoverDataArray> & NiPointer<BSNavmeshObstacleCoverDataArray>::operator=(NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template NiPointer<BSNavmeshObstacleCoverDataArray> & NiPointer<BSNavmeshObstacleCoverDataArray>::operator=(BSNavmeshObstacleCoverDataArray *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template struct EmitConversion<NiPointer<BSNavmeshObstacleCoverData>, BSNavmeshObstacleCoverData *>;
template BSNavmeshObstacleCoverData * NiPointer<BSNavmeshObstacleCoverData>::operator->() const;
template BSNavmeshObstacleCoverDataArray * NiPointer<BSNavmeshObstacleCoverDataArray>::operator->() const;
template BSNavmeshObstacleCoverData * NiPointer<BSNavmeshObstacleCoverData>::Acquire(BSNavmeshObstacleCoverData *);
template BSNavmeshObstacleCoverDataArray * NiPointer<BSNavmeshObstacleCoverDataArray>::Acquire(BSNavmeshObstacleCoverDataArray *);
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::DecRefCount();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<BSNavmeshObstacleCoverData> const & BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>>::GetAt(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> &) const;
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> &) const;
template NiPointer<BSNavmeshObstacleCoverData> & BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::IncRefCount();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiPointer<BSNavmeshObstacleCoverDataArray> const & BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::QValue() const;
template NiPointer<BSNavmeshObstacleCoverDataArray> const & BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSNavmeshObstacleCoverData>::Release(BSNavmeshObstacleCoverData *);
template void NiPointer<BSNavmeshObstacleCoverDataArray>::Release(BSNavmeshObstacleCoverDataArray *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>>::SetAt(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>::SetValue(NiPointer<BSNavmeshObstacleCoverDataArray> const &);
template void BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, ::BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<BSNavmeshObstacleCoverDataArray> const &);

#ifdef BETAVERSION
template void BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSNavmeshObstacleCoverData> const &>(unsigned int, unsigned int, NiPointer<BSNavmeshObstacleCoverData> const &);
template BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>>::BSTArrayConstIterator(NiPointer<BSNavmeshObstacleData> const *);
template BSTArrayIterator<NiPointer<BSNavmeshObstacleData>>::BSTArrayIterator(NiPointer<BSNavmeshObstacleData> *);
template NiPointer<BSNavmeshReferenceObstacleArray>::NiPointer(BSNavmeshReferenceObstacleArray *);
template BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<BSNavmeshObstacleData>>::~BSTArrayIterator();
template NiPointer<BSNavmeshObstacleData>::~NiPointer();
template NiPointer<BSNavmeshReferenceObstacleArray>::~NiPointer();
template NiPointer<BSNavmeshObstacleCoverData> & NiPointer<BSNavmeshObstacleCoverData>::operator=(BSNavmeshObstacleCoverData *);
template bool BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>>::operator!=(BSTArrayConstIterator<NiPointer<BSNavmeshObstacleData>> const &) const;
template BSNavmeshObstacleData * NiPointer<BSNavmeshObstacleData>::operator->() const;
template BSNavmeshReferenceObstacleArray * NiPointer<BSNavmeshReferenceObstacleArray>::operator->() const;
template NiPointer<BSNavmeshObstacleData> & BSTArrayIterator<NiPointer<BSNavmeshObstacleData>>::operator*() const;
template BSNavmeshObstacleData & NiPointer<BSNavmeshObstacleData>::operator*() const;
template BSTArrayIterator<NiPointer<BSNavmeshObstacleData>> & BSTArrayIterator<NiPointer<BSNavmeshObstacleData>>::operator++();
template BSNavmeshReferenceObstacleArray * NiPointer<BSNavmeshReferenceObstacleArray>::Acquire(BSNavmeshReferenceObstacleArray *);
template unsigned int BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator>::Add(NiPointer<BSNavmeshObstacleCoverData> const &);
template void BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<BSNavmeshObstacleData>::Release(BSNavmeshObstacleData *);
template void NiPointer<BSNavmeshReferenceObstacleArray>::Release(BSNavmeshReferenceObstacleArray *);
template BSTArrayIterator<NiPointer<BSNavmeshObstacleData>> BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSNavmeshObstacleData>> BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>::end();
#endif

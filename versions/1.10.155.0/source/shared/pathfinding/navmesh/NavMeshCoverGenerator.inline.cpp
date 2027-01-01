// The inline functions and templates of headers that the original's compiler wrote out for NavMeshCoverGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NiPoint3;
struct __declspec(dllexport) BSNavmeshTriangle;
class __declspec(dllexport) bhkCollisionFilter;
class __declspec(dllexport) BSTestObjects;
class __declspec(dllexport) NavMeshArray;
class __declspec(dllexport) BSNavmeshInfo;
class __declspec(dllexport) BSNavmesh;
class __declspec(dllexport) BSNavmeshObstacleCoverData;
class __declspec(dllexport) BSNavmeshCoverEdge;
class __declspec(dllexport) NavMeshCoverGenerator;
struct __declspec(dllexport) hknpRayCastQueryResult;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bsmain/bstestobjects.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshprimitives.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "shared/fileio/tes.h"
#include "shared/misc/gridcell.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesharray.h"
#include "shared/pathfinding/navmesh/navmeshcovergenerator.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::ConditionalRemove<BSContainer::ForEachResult (unsigned int, unsigned int, bool &)>(BSContainer::ForEachResult (&)(unsigned int, unsigned int, bool &));
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template unsigned int Find<NiPoint3, bool (NiPoint3 const &, NiPoint3 const &), BSScrapArrayAllocator, NiPoint3>(BSTArray<NiPoint3, BSScrapArrayAllocator> const &, NiPoint3 const &, unsigned int, bool (&)(NiPoint3 const &, NiPoint3 const &));
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, unsigned int const &)>(void (&)(unsigned int const &, unsigned int const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, unsigned int const &)>(void (&)(unsigned __int64 const &, unsigned int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresent<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresentImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template NavMeshCoverGenerator::EdgeGroup && std::move<NavMeshCoverGenerator::EdgeGroup &>(NavMeshCoverGenerator::EdgeGroup &);
template BSScrapArray<NiPoint3>::BSScrapArray(unsigned int);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::BSTArray(BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>> const &);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArray<NavMeshCoverGenerator::CoverEdge, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NavMeshCoverGenerator::Edge, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NavMeshCoverGenerator::EdgeGroup, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NavMeshCoverGenerator::HeightData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint3, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<64> *);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<96> *);
template BSTDefaultScatterTable<unsigned __int64, unsigned int>::BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::BSTDefaultScrapScatterTable();
template BSTHashMap<unsigned __int64, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<unsigned __int64, unsigned int>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, unsigned int const &);
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::BSTScrapHashMap();
template BSTSingletonSDM<NavMeshCoverGenerator, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>::BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<unsigned int, 16>::BSTSmallArray(BSTSmallArray<unsigned int, 16> const &);
template BSTSmallArray<unsigned int, 16>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<64>::BSTSmallArrayHeapAllocator();
template BSTSmallArrayHeapAllocator<96>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::~BSTArray();
template BSTArray<NiPoint3, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::~BSTArrayAllocatorFunctor();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::~BSTArrayAllocatorFunctor();
template BSTDefaultScatterTable<unsigned __int64, unsigned int>::~BSTDefaultScatterTable();
template BSTDefaultScrapScatterTable<unsigned int, unsigned int>::~BSTDefaultScrapScatterTable();
template BSTHashMap<unsigned __int64, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, unsigned int>::~BSTScrapHashMap();
template BSTSingletonSDM<NavMeshCoverGenerator, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>::~BSTSingletonSDMOpStaticBuffer();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const &);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator=(NavMesh *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator==(NavMesh const *) const;
template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=(NavMesh const *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template unsigned short & BSTArray<unsigned short, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::operator[](unsigned int) const;
template BSNavmeshTriangle & BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshVertex & BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPoint3 const & BSTArray<NiPoint3, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSNavmeshObstacleCoverData * NiPointer<BSNavmeshObstacleCoverData>::operator->() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template unsigned int BSTArray<unsigned short, BSScrapArrayAllocator>::Add(unsigned short &&);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::Add(unsigned int const &);
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::Add(NiPoint3 const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Allocate(unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Allocate(unsigned int, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template bool BSTSmallArrayHeapAllocator<64>::Allocate(unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<96>::Allocate(unsigned int, unsigned int);
template struct Emit<unsigned char (*)(unsigned char, unsigned char), &BSMIN>;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::Clear(bool);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, unsigned int const &);
template NavMeshCoverGenerator * BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>::Create();
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Deallocate() const;
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Deallocate() const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSmallArrayHeapAllocator<64>::Deallocate();
template void BSTSmallArrayHeapAllocator<96>::Deallocate();
template void BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>::Destroy(NavMeshCoverGenerator *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::GetAt(unsigned int const &, unsigned int &) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::GetAt(unsigned __int64 const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, unsigned int &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, unsigned int &) const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<NavMeshCoverGenerator, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::InitSDM();
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<NavMeshCoverGenerator, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::KillSDM();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<void (*)(NiPoint3 &, const NiMatrix3 &, const NiPoint3 &, const NiPoint3 &), &NiMatrixTimesPointPlusPoint>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, unsigned int const &);
template unsigned int BSTSmallArrayHeapAllocator<64>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<96>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>::QBuffer();
template void * BSTSmallArrayHeapAllocator<64>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<64>::QBuffer() const;
template void * BSTSmallArrayHeapAllocator<96>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<96>::QBuffer() const;
template NavMeshCoverGenerator & BSTSingletonSDM<NavMeshCoverGenerator, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template NavMeshCoverGenerator & BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::QInstance();
template NavMeshCoverGenerator *& BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator>>>::QInstancePtr();
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, unsigned int>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned __int64, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<64>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTSmallArrayHeapAllocator<96>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::Remove(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::Reserve(unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ReserveImpl(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::Set(unsigned int const &, unsigned int const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, unsigned int>::Set(BSTScatterTableDefaultKVStorage<unsigned int, unsigned int> const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, unsigned int, BSTDefaultScatterTable<unsigned __int64, unsigned int>>>::SetAt(unsigned __int64 const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTDefaultScrapScatterTable<unsigned int, unsigned int>>>::SetAtIfNotPresent(unsigned int const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtIfNotPresentImpl(unsigned int const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, unsigned int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<unsigned __int64, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArrayInternal::SwapItems<NavMeshCoverGenerator::CoverEdge, 96>::Swap(NavMeshCoverGenerator::CoverEdge *, NavMeshCoverGenerator::CoverEdge *);
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::begin() const;
template BSTArrayConstIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<64>>::end() const;
#endif

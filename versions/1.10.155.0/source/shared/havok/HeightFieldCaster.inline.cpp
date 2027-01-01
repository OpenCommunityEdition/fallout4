// The inline functions and templates of headers that the original's compiler wrote out for HeightFieldCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdGsk { struct __declspec(dllexport) GetClosestPointInput; }
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkTransformf;
struct __declspec(dllexport) hknpBodyId;
class __declspec(dllexport) hknpCollisionFilter;
struct __declspec(dllexport) hknpShapeCastQuery;
struct __declspec(dllexport) hknpShapeKeyPath;
struct __declspec(dllexport) hknpShapeQueryInfo;
class __declspec(dllexport) hknpAllHitsCollector;
class __declspec(dllexport) hknpBSCustomCollisionFilter;
class __declspec(dllexport) hknpFlippedGetClosestPointsQueryCollector;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) TESObjectLAND;
class __declspec(dllexport) TESWorldSpace;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpShape;
struct __declspec(dllexport) hknpCollisionResult;
class __declspec(dllexport) hkLifoAllocator;
class __declspec(dllexport) hknpBodyManager;
struct __declspec(dllexport) hkcdRay;
namespace hkcdGsk { struct __declspec(dllexport) GetClosestPointOutput; }
class __declspec(dllexport) hknpCollisionQueryCollector;
struct __declspec(dllexport) hknpShapeInstance;
struct __declspec(dllexport) hknpShapeCastQueryResult;
class __declspec(dllexport) hknpExternMeshShape;
class __declspec(dllexport) hkRotationf;
namespace hkcdGsk { struct __declspec(dllexport) Cache; }
class __declspec(dllexport) hkMemoryRouter;

#include <limits>
#include <new>
#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/allocator/lifo/hklifoallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/math/matrix/hktransformutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/geometry/internal/algorithms/distance/hkcddistancepointtriangle.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/collector/hknpflippedgetclosestpointsquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/heightfieldcaster.local.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
#endif
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int);
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int, BSIntToType<4>);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<TESObjectCELL *>(BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, int const &, TESObjectCELL *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<TESObjectCELL const *>(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> const *, unsigned int, TESObjectCELL const *const &, TESObjectCELL const *&) const;
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (TESObjectCELL const *const &, TESObjectCELL const *const &)>(void (&)(TESObjectCELL const *const &, TESObjectCELL const *const &), bool);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, TESObjectREFR *const &, NiPointer<TESObjectREFR> const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, unsigned int, TESObjectCELL const *const &, TESObjectCELL const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(TESObjectREFR *const &, NiPointer<TESObjectREFR> const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(TESObjectCELL const *const &, TESObjectCELL const *const &, BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int hkVector4fComparison::allAreSet<7>() const;
template unsigned int hkVector4f::allEqual<3>(hkVector4f const &, hkSimdFloat32 const &) const;
template void hkArrayUtil::destruct<hknpCollisionResult>(hknpCollisionResult *, int, hkTrait::TraitBool<0>);
template void hkSimdFloat32::div<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &);
template hkSimdFloat32 const hkVector4f::dot<3>(hkVector4f const &) const;
template hkVector4f const & hkMatrix3f::getColumn<1>() const;
template hkVector4f const & hkTransformf::getColumn<1>() const;
template hkVector4f const & hkMatrix3f::getColumn<2>() const;
template hkVector4f const & hkTransformf::getColumn<2>() const;
template hkVector4f const & hkMatrix3f::getColumn<3>() const;
template hkVector4f const & hkTransformf::getColumn<3>() const;
template hkVector4f & hkMatrix3f::getColumn<0>();
template hkVector4f const & hkMatrix3f::getColumn<0>() const;
template hkVector4f const & hkTransformf::getColumn<0>() const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<33>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<35>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<38>();
template hkcdVertex * hkAllocateStack<hkcdVertex>(int, char const *);
template void hkDeallocateStack<hkcdVertex>(hkcdVertex *, int);
template hkSimdFloat32 const hkVector4f::lengthSquared<3>() const;
template hkSimdFloat32 const hkVector4f::normalizeWithLength<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template hkSimdFloat32 const hkVector4f::normalizeWithLength<3>();
template void hkMatrix3f::setColumn<1>(hkVector4f const &);
template void hkTransformf::setColumn<1>(hkVector4f const &);
template void hkMatrix3f::setColumn<2>(hkVector4f const &);
template void hkTransformf::setColumn<2>(hkVector4f const &);
template void hkMatrix3f::setColumn<3>(hkVector4f const &);
template void hkTransformf::setColumn<3>(hkVector4f const &);
template void hkMatrix3f::setColumn<0>(hkVector4f const &);
template void hkTransformf::setColumn<0>(hkVector4f const &);
template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &, hkSimdFloat32 const &);
template void hkSimdFloat32::setDiv<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)1>(hkSimdFloat32 const &, hkSimdFloat32 const &);
template void hkVector4f::setDiv<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)1>(hkVector4f const &, hkVector4f const &);
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<4>>;
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
template void hkMath::swap<hknpTriangleShape *>(hknpTriangleShape *&, hknpTriangleShape *&);
template BSTBTree<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScatterTable<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESObjectREFR *, NiPointer<TESObjectREFR>>::BSTScatterTableDefaultKVStorage(TESObjectREFR *const &, NiPointer<TESObjectREFR> const &);
template BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, NiPointer<TESObjectREFR> const &);
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, TESObjectCELL const *const &, TESObjectCELL const *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScrapSet<TESObjectREFR *>::BSTScrapSet();
template BSTSet<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<TESObjectCELL const *, TESObjectCELL const *>::BSTSetKeyValuePolicy(TESObjectCELL const *const &, TESObjectCELL const *const &);
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template hkArray<hknpCollisionResult, hkContainerHeapAllocator>::hkArray(hknpCollisionResult *, int, int);
template hkArrayBase<hknpCollisionResult>::hkArrayBase(hknpCollisionResult *, int, int);
template hkEnum<hknpCollisionFilter::Type, unsigned char>::hkEnum(hknpCollisionFilter::Type);
template hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::hkHandle(int);
template hkPadSpu<unsigned int>::hkPadSpu(unsigned int);
template hkPadSpu<float>::hkPadSpu(float);
template hkPadSpu<hknpShapeKeyMask const *>::hkPadSpu();
template hkPadSpu<hkTransformf const *>::hkPadSpu();
template hkPadSpu<hknpBody const *>::hkPadSpu();
template hkPadSpu<hknpShape const *>::hkPadSpu();
template hkRefPtr<hknpSphereShape>::hkRefPtr();
template BSTScrapSet<TESObjectREFR *>::Entry::Entry(BSTScrapSet<TESObjectREFR *>::Entry const &);
template BSTScrapSet<TESObjectREFR *>::Entry::Entry();
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTree<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScatterTable<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<TESObjectREFR *, NiPointer<TESObjectREFR>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScrapSet<TESObjectREFR *>::~BSTScrapSet();
template BSTSetBase<BSTSetTraits<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<TESObjectCELL const *, TESObjectCELL const *>::~BSTSetKeyValuePolicy();
template hkArray<hknpCollisionResult, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpCollisionResult>::~hkArrayBase();
template hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator>::~hkInplaceArray();
template hkRefPtr<hknpSphereShape>::~hkRefPtr();
template BSTScrapSet<TESObjectREFR *>::Entry::~Entry();
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(TESObjectREFR *const &);
template void hkPadSpu<hknpShapeKeyMask const *>::operator=(hknpShapeKeyMask const *);
template void hkPadSpu<hkTransformf const *>::operator=(hkTransformf const *);
template void hkPadSpu<hknpBody const *>::operator=(hknpBody const *);
template void hkPadSpu<hknpShape const *>::operator=(hknpShape const *);
template BSTScrapSet<TESObjectREFR *>::Entry const & BSTScrapSet<TESObjectREFR *>::Entry::operator=(BSTScrapSet<TESObjectREFR *>::Entry const &);
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(TESObjectREFR *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<TESObjectREFR> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(TESObjectCELL const *const &);
template hkFreeListArrayElement<hknpShapeInstance> const & hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::operator[](int) const;
template hknpShapeInstance const & hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::operator[](hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>) const;
template struct EmitConversion<hkPadSpu<unsigned int>, unsigned int>;
template struct EmitConversion<hkPadSpu<float>, float>;
template struct EmitConversion<hkPadSpu<hkTransformf const *>, hkTransformf const *>;
template struct EmitConversion<hkPadSpu<hknpBody const *>, hknpBody const *>;
template struct EmitConversion<hkPadSpu<hknpShape const *>, hknpShape const *>;
template struct EmitConversion<hkRefPtr<hknpBSWorld>, hknpBSWorld *>;
template struct EmitConversion<hkRefPtr<hknpSphereShape>, hknpSphereShape *>;
template hkTransformf const * hkPadSpu<hkTransformf const *>::operator->() const;
template hknpBody const * hkPadSpu<hknpBody const *>::operator->() const;
template hknpShape const * hkPadSpu<hknpShape const *>::operator->() const;
template BSContainer::ForEachResult BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(TESObjectREFR *const &, TESObjectREFR *const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(TESObjectREFR *const &);
template bool BSTScrapSet<TESObjectREFR *>::AddElement(TESObjectREFR *const &);
template bool BSTSetBase<BSTSetTraits<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(TESObjectCELL const *const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template struct Emit<int (*)(short, int), &BSMAX>;
template struct Emit<int (*)(short, int), &BSMIN>;
template void BSTSetBase<BSTSetTraits<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, TESObjectREFR *const &, NiPointer<TESObjectREFR> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, TESObjectCELL const *const &, TESObjectCELL const *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *) const;
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *);
template struct Emit<float (*)(float), &FloatFloor>;
template struct Emit<int (*)(float), &FloatToIntFloor>;
template struct Emit<float (*)(float), &FloatTrim>;
template bool BSTHashMapBase<BSTHashMapTraits<int, TESObjectCELL *, BSTDefaultScatterTable<int, TESObjectCELL *>>>::GetAt(int const &, TESObjectCELL *&) const;
template BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, int const &) const;
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> const *, unsigned int, TESObjectCELL const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(int const &, TESObjectCELL *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(TESObjectCELL const *const &, TESObjectCELL const *&) const;
template bool BSTScrapSet<TESObjectREFR *>::GetIsElement(TESObjectREFR *const &) const;
template bool BSTSetBase<BSTSetTraits<TESObjectCELL const *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(TESObjectCELL const *const &) const;
template BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *);
template unsigned int BSTScatterTableDefaultHashPolicy<int>::Hash(int const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESObjectREFR *>::Hash(TESObjectREFR *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>::Hash(TESObjectCELL const *const &) const;
template BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(TESObjectCELL const *const &, TESObjectCELL const *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(TESObjectREFR *const &) const;
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(TESObjectREFR *const &) const;
template struct Emit<bool (TESObjectREFR::*)() const, &TESObjectREFR::QIsGroundPiece>;
template int const & BSTScatterTableDefaultKVStorage<int, TESObjectCELL *>::QKey() const;
template TESObjectREFR *const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, NiPointer<TESObjectREFR>>::QKey() const;
template int const & BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template TESObjectREFR *const & BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template TESObjectCELL const *const & BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>::QKey() const;
template TESObjectCELL const *const & BSTSetKeyValuePolicy<TESObjectCELL const *, TESObjectCELL const *>::QKey() const;
template TESObjectREFR *const & BSTScrapSet<TESObjectREFR *>::Entry::QKey() const;
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template TESObjectCELL *const & BSTScatterTableDefaultKVStorage<int, TESObjectCELL *>::QValue() const;
template NiPointer<TESObjectREFR> const & BSTScatterTableDefaultKVStorage<TESObjectREFR *, NiPointer<TESObjectREFR>>::QValue() const;
template TESObjectCELL *const & BSTScatterTableEntry<int, TESObjectCELL *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPointer<TESObjectREFR> const & BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template TESObjectCELL const *const & BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>::QValue() const;
template TESObjectCELL const *const & BSTSetKeyValuePolicy<TESObjectCELL const *, TESObjectCELL const *>::QValue() const;
template TESObjectREFR *const & BSTScrapSet<TESObjectREFR *>::Entry::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTScrapSet<TESObjectREFR *>::Entry::Set(TESObjectREFR *const &, TESObjectREFR *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, TESObjectREFR *, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(TESObjectREFR *const &, TESObjectREFR *const &);
template bool BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, BSTDefaultScatterTable<TESObjectREFR *, NiPointer<TESObjectREFR>>>>::SetAt(TESObjectREFR *const &, NiPointer<TESObjectREFR> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy> *);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(TESObjectREFR *const &, TESObjectREFR *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(TESObjectREFR *const &, NiPointer<TESObjectREFR> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(TESObjectCELL const *const &, TESObjectCELL const *const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESObjectREFR *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<TESObjectREFR *, NiPointer<TESObjectREFR>>::SetValue(NiPointer<TESObjectREFR> const &);
template void BSTScatterTableEntry<TESObjectREFR *, NiPointer<TESObjectREFR>, ::BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<TESObjectREFR> const &);
template void BSTScatterTableEntry<TESObjectCELL const *, TESObjectCELL const *, ::BSTSetKeyValuePolicy>::SetValue(TESObjectCELL const *const &);
template void BSTSetKeyValuePolicy<TESObjectCELL const *, TESObjectCELL const *>::SetValue(TESObjectCELL const *const &);
template void BSTScrapSet<TESObjectREFR *>::Entry::SetValue(TESObjectREFR *const &);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template struct Emit<int (*)(float), &WorldToCellCoord>;
template void hkArrayBase<hknpCollisionResult>::_clearAndDeallocate(hkMemoryAllocator &);
template unsigned int hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::_isAllocated(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, hkTrait::TraitBool<1>) const;
template void hkTransformUtilImpl<float>::_mulTransformTransform(hkTransformf const &, hkTransformf const &, hkTransformf *);
template hknpCollisionResult const * hkArrayBase<hknpCollisionResult>::begin() const;
template hkcdVertex const * hkRelArray<hkcdVertex>::begin() const;
template void hkArrayBase<hknpCollisionResult>::clear();
template void hkArray<hknpCollisionResult, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot3_3vs3>;
template unsigned short hkFlags<hknpShape::FlagsEnum, unsigned short>::get(unsigned short) const;
template int hkArrayBase<hknpCollisionResult>::getCapacity() const;
template int hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::getCapacity() const;
template hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator::getIndex() const;
template int hkArrayBase<hkFreeListArrayElement<hknpShapeInstance>>::getSize() const;
template int hkArrayBase<hknpCollisionResult>::getSize() const;
template unsigned short hkRelArray<hkcdVertex>::getSize() const;
template hknpShapeInstance const & hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator::getValue() const;
template struct Emit<const hkRelArray<hkcdVertex> & (hknpConvexShape::*)() const, &hknpConvexShape::getVertices>;
template bool hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance>::Iterator::isValid() const;
template struct Emit<short (*)(), &std::numeric_limits<short>::max>;
template struct Emit<short (*)(), &std::numeric_limits<short>::min>;
template void hkVector4UtilImpl<float>::rotatePoints(hkMatrix3f const &, hkVector4f const *, int, hkVector4f *);
template void hkRefPtr<hknpSphereShape>::setAndDontIncrementRefCount(hknpSphereShape *);
template unsigned int hkPadSpu<unsigned int>::val() const;
template hknpShape const * hkPadSpu<hknpShape const *>::val() const;
template hknpBSWorld * hkRefPtr<hknpBSWorld>::val() const;
template hknpSphereShape * hkRefPtr<hknpSphereShape>::val() const;
template short hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>::value() const;
template struct Emit<const hknpBody & (hknpWorld::*)(hknpBodyId) const, &hknpWorld::getBody>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESWorldSpace::CellDims(); }
#pragma inline_depth()

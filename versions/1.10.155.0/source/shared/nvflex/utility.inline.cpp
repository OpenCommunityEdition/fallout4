// The inline functions and templates of headers that the original's compiler wrote out for utility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace NVFlex { struct __declspec(dllexport) Triangle; }
struct __declspec(dllexport) hkGeometry;
struct __declspec(dllexport) hkStridedVertices;
struct __declspec(dllexport) hknpShapeCollector;
struct __declspec(dllexport) hknpShapeCollectorWithInplaceTriangle;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) NiQuaternion;
class __declspec(dllexport) CFilter;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) bhkNPCollisionObjectBase;
class __declspec(dllexport) bhkNPCollisionObject;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hknpTriangleShape;
class __declspec(dllexport) hkcdVertex;
class __declspec(dllexport) hknpInplaceTriangleShape;
class __declspec(dllexport) hknpBSWorld;
class __declspec(dllexport) hkAabb;
class __declspec(dllexport) hknpBody;
class __declspec(dllexport) hkIntSpaceUtil;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hknpShape;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/hkstridedvertices.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "sdk/nvidia/include/flex.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/nvflex/pinnedarrayallocator.h"
#include "shared/nvflex/utility.h"
#include "shared/nvflex/utility.local.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicolor.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
void (*phkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH)(const hkMxVectorf<4> &, const hkMxVectorf<4> &, hkMxVectorf<4> &) = &hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirectionH;
template void ArrayQuickSortRecursive<NiPoint3, NVFlex::ArrayQuickSortFunctorNiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &, NVFlex::ArrayQuickSortFunctorNiPoint3 const &, unsigned int, unsigned int);
template unsigned int BSCRC32::CRC<NiPoint3>(NiPoint3 const &, unsigned int);
template unsigned int BSCRC32::CRC<NiPoint3, BSIntToType<12>>(NiPoint3 const &, unsigned int, BSIntToType<12>);
template void BSTArray<int, BSTArrayHeapAllocator>::ConstructItems<int const &>(unsigned int, unsigned int, int const &);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<unsigned int>(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPoint3 const &, unsigned int &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPoint3 const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiPoint3 const &, unsigned int const &)>(void (&)(NiPoint3 const &, unsigned int const &), bool);
template void QuickSort<NiPoint3, NVFlex::ArrayQuickSortFunctorNiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &, NVFlex::ArrayQuickSortFunctorNiPoint3 const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiPoint3 const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiPoint3 const &, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned char * hkMemoryAllocator::_bufAlloc<unsigned char>(int &);
template hkVector4f * hkMemoryAllocator::_bufAlloc<hkVector4f>(int &);
template void hkArrayUtil::construct<hkVector4f>(hkVector4f *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned char>(unsigned char *, int, unsigned char const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<int>(int *, int, int const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<unsigned char>(unsigned char *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<int>(int *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkVector4f>(hkVector4f *, int, hkTrait::TraitBool<1>);
template void hkMxVectorf<4>::getVector<1>(hkVector4f &) const;
template void hkMxVectorf<4>::getVector<2>(hkVector4f &) const;
template void hkMxVectorf<4>::getVector<3>(hkVector4f &) const;
template void hkMxVectorf<4>::getVector<0>(hkVector4f &) const;
template hkSimdFloat32 const hkVector4f::lengthInverse<3>() const;
template int && std::move<int &>(int &);
template NVFlex::Triangle && std::move<NVFlex::Triangle &>(NVFlex::Triangle &);
template void hkMxVectorUtil::rotateDirection<4>(hkMxVectorf<4> const &, hkMxVectorf<4> const &, hkMxVectorf<4> &);
template void hkVector4f::setBroadcast<1>(hkVector4f const &);
template void hkVector4f::setBroadcast<2>(hkVector4f const &);
template void hkVector4f::setBroadcast<0>(hkVector4f const &);
template void hkMxVectorf<4>::setVector<1>(hkVector4f const &);
template void hkMxVectorf<4>::setVector<2>(hkVector4f const &);
template void hkMxVectorf<4>::setVector<3>(hkVector4f const &);
template void hkMxVectorf<4>::setVector<0>(hkVector4f const &);
template BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDefaultScatterTable<NiPoint3, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<NiPoint3, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPoint3>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<NiPoint3, unsigned int>::BSTScatterTableDefaultKVStorage(NiPoint3 const &, unsigned int const &);
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, NiPoint3 const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int, unsigned char const &);
template hkArray<int, hkContainerHeapAllocator>::hkArray();
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::hkArray();
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<unsigned char>::hkArrayBase();
template hkArrayBase<int>::hkArrayBase();
template hkArrayBase<hkGeometry::Triangle>::hkArrayBase();
template hkArrayBase<hkVector4f>::hkArrayBase();
template hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::hkFixedInplaceArray();
template BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<NiPoint3, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<NiPoint3, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<NiPoint3>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template hkArray<unsigned char, hkContainerHeapAllocator>::~hkArray();
template hkArray<int, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkVector4f, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<unsigned char>::~hkArrayBase();
template hkArrayBase<int>::~hkArrayBase();
template hkArrayBase<hkGeometry::Triangle>::~hkArrayBase();
template hkArrayBase<hkVector4f>::~hkArrayBase();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned int const &);
template NVFlex::Triangle & BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned char & hkArrayBase<unsigned char>::operator[](int);
template unsigned short const & hkArrayBase<unsigned short>::operator[](int) const;
template int & hkArrayBase<int>::operator[](int);
template hkGeometry::Triangle & hkArrayBase<hkGeometry::Triangle>::operator[](int);
template hkVector4f & hkArrayBase<hkVector4f>::operator[](int);
template hkcdVertex const & hkRelArray<hkcdVertex>::operator[](int) const;
template unsigned int BSTArray<int, BSTArrayHeapAllocator>::Add(int &&);
template unsigned int BSTArray<int, BSTArrayHeapAllocator>::Add(int const &);
template unsigned int BSTArray<int, NVFlex::PinnedArrayAllocator>::Add();
template unsigned int BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::Add();
template unsigned int BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::Add();
template unsigned int BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::Add(NVFlex::Triangle &&);
template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::Add(NiPoint3 const &);
template unsigned int BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::Add();
template unsigned int BSTArray<int, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<int, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, NiPoint3 const &, unsigned int const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::GetAt(NiPoint3 const &, unsigned int &) const;
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPoint3 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(NiPoint3 const &, unsigned int &) const;
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<NiQuaternion & (*)(NiQuaternion &, const hkQuaternionf &), &HK2NI>;
template struct Emit<NiPoint3 & (*)(NiPoint3 &, const hkVector4f &), &HK2NINS>;
template unsigned int BSTScatterTableDefaultHashPolicy<NiPoint3>::Hash(NiPoint3 const &) const;
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiPoint3 const &, unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::QContainsKey(NiPoint3 const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiPoint3 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(NiPoint3 const &) const;
template NiPoint3 const & BSTScatterTableDefaultKVStorage<NiPoint3, unsigned int>::QKey() const;
template NiPoint3 const & BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned int const & BSTScatterTableDefaultKVStorage<NiPoint3, unsigned int>::QValue() const;
template unsigned int const & BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<int, BSTArrayHeapAllocator>::RemoveLast();
template bool BSTHashMapBase<BSTHashMapTraits<NiPoint3, unsigned int, BSTDefaultScatterTable<NiPoint3, unsigned int>>>::SetAt(NiPoint3 const &, unsigned int const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiPoint3 const &, unsigned int const &);
template bool BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiPoint3>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiPoint3, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<NiPoint3, unsigned int, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
template void BSTArray<NiPoint3, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<NiPoint3, 12>::Swap(NiPoint3 *, NiPoint3 *);
template void hkArrayBase<unsigned char>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<int>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometry::Triangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVector4f>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<int>::_pushBack(hkMemoryAllocator &, int const &);
template void hkArrayBase<unsigned char>::_setDataUnchecked(unsigned char *, int, int);
template void hkArrayBase<hkVector4f>::_setDataUnchecked(hkVector4f *, int, int);
template hkVector4f * hkRelArray<hkVector4f>::begin();
template void hkArrayBase<unsigned char>::clear();
template void hkArrayBase<int>::clear();
template void hkArrayBase<hkGeometry::Triangle>::clear();
template void hkArrayBase<hkVector4f>::clear();
template void hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::clear();
template void hkArray<unsigned char, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<int, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVector4f, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<unsigned char>::getCapacity() const;
template int hkArrayBase<int>::getCapacity() const;
template int hkArrayBase<hkGeometry::Triangle>::getCapacity() const;
template int hkArrayBase<hkVector4f>::getCapacity() const;
template int hkArrayBase<int>::getSize() const;
template int hkArrayBase<hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkGeometry::Triangle>::getSize() const;
template int hkArrayBase<hkVector4f>::getSize() const;
template void hkArray<int, hkContainerHeapAllocator>::pushBack(int const &);
template struct Emit<void (hknpShape::GetShapeKeysConfig::*)(), &hknpShape::GetShapeKeysConfig::reset>;
template void hkVector4UtilImpl<float>::setNormalOfTriangle(hkVector4f &, hkVector4f const &, hkVector4f const &, hkVector4f const &);

#ifdef BETAVERSION
template void BSTArray<NiColorA, BSTArrayHeapAllocator>::ConstructItems<NiColorA const &>(unsigned int, unsigned int, NiColorA const &);
template unsigned short && std::move<unsigned short &>(unsigned short &);
template NiColorA & BSTArray<NiColorA, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<unsigned short, BSTArrayHeapAllocator>::Add(unsigned short &&);
template unsigned int BSTArray<NiColorA, BSTArrayHeapAllocator>::Add(NiColorA const &);
template unsigned int BSTArray<unsigned short, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiColorA, BSTArrayHeapAllocator>::AddUninitialized();
#endif

// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_max2_int_unsigned_int)(int, unsigned int) = &hkMath::max2<int, unsigned int>;
template int hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::StoreCast<hknpShape const *>(hknpShape const *);
template void hkArrayUtil::construct<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpShapeViewerImpl::ShapeDisplayGeometry *>(hknpShapeViewerImpl::ShapeDisplayGeometry **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkTransformf>(hkTransformf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hknpShapeViewer::Group *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeViewer::WorldData *>(hknpShapeViewer::WorldData **, int, hknpShapeViewer::WorldData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewerImpl::ShapeDisplayGeometry *>(hknpShapeViewerImpl::ShapeDisplayGeometry **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewer::WorldData *>(hknpShapeViewer::WorldData **, int, hkTrait::TraitBool<1>);
template void hkAlgorithm::explicitStackQuickSort<hknpBodyId>(hknpBodyId *, int);
template void hkReferencedObject::removeReferences<hknpShapeViewerImpl::ShapeDisplayGeometry>(hknpShapeViewerImpl::ShapeDisplayGeometry const *const *, int, int);
template hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShapeViewer::Group *>::hkArrayBase();
template hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::hkArrayBase();
template hkArrayBase<hknpShapeViewer::WorldData *>::hkArrayBase();
template hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hkMapBase(hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::InternalInitializer);
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hkMapBase();
template hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::hkPointerMap();
#endif

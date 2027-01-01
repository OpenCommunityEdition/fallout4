// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaBone;
class __declspec(dllexport) hkaSkeleton;

#include <xmmintrin.h>
#include "havok/animation/physicsbridge/ragdollutils/hknpragdollutils.local.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/filter/group/hknpgroupcollisionfilter.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/queue/hkqueue.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void hkArrayUtil::construct<hkaBone>(hkaBone *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpConstraintCinfo>(hknpConstraintCinfo *, int, hknpConstraintCinfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpRagdollUtils::ConstraintTreeNode *>(hknpRagdollUtils::ConstraintTreeNode **, int, hkTrait::TraitBool<1>);
template hknpConstraintCinfo const * hkAddByteOffsetConst<hknpConstraintCinfo>(hknpConstraintCinfo const *, __int64);
template hknpRagdollUtils::ConstraintTreeNode const ** hkAllocateChunk<hknpRagdollUtils::ConstraintTreeNode const *>(int, int);
template void hkDeallocateChunk<hknpRagdollUtils::ConstraintTreeNode const *>(hknpRagdollUtils::ConstraintTreeNode const **, int, int);
template hkArray<hknpRagdollUtils::ConstraintTreeNode *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::hkArrayBase();
template hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::hkQueue();
template hkArray<hknpRagdollUtils::ConstraintTreeNode *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::~hkArrayBase();
template hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::~hkQueue();
template hknpRagdollUtils::ConstraintTreeNode *& hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::operator[](int);
template hknpRagdollUtils::ConstraintTreeNode *const & hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::operator[](int) const;
template void hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::_clearAndDeallocate(hkMemoryAllocator &);
template short & hkArrayBase<short>::_expandOne(hkMemoryAllocator &);
template hkQsTransformf & hkArrayBase<hkQsTransformf>::_expandOne(hkMemoryAllocator &);
template hkaBone & hkArrayBase<hkaBone>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::_pushBack(hkMemoryAllocator &, hknpRagdollUtils::ConstraintTreeNode *const &);
template void hkArrayBase<hknpConstraintCinfo>::_pushBack(hkMemoryAllocator &, hknpConstraintCinfo const &);
template hkResult hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::clear();
template void hkArray<hknpRagdollUtils::ConstraintTreeNode *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::enqueue(hknpRagdollUtils::ConstraintTreeNode const *const &);
template short & hkArray<short, hkContainerHeapAllocator>::expandOne();
template hkQsTransformf & hkArray<hkQsTransformf, hkContainerHeapAllocator>::expandOne();
template hkaBone & hkArray<hkaBone, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::getCapacity() const;
template int hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>::getNewSystemGroup();
template int hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::getSize() const;
template void hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::increaseCapacity();
template int hkArrayBase<hknpRagdollUtils::ConstraintTreeNode *>::indexOf(hknpRagdollUtils::ConstraintTreeNode *const &, int, int) const;
template hkBool hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::isEmpty() const;
template void hkArray<hknpRagdollUtils::ConstraintTreeNode *, hkContainerHeapAllocator>::pushBack(hknpRagdollUtils::ConstraintTreeNode *const &);
template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::pushBack(hknpConstraintCinfo const &);
template void hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::releaseMemory();
template hkResult hkArray<hknpRagdollUtils::ConstraintTreeNode *, hkContainerHeapAllocator>::reserve(int);
template void hkQueue<hknpRagdollUtils::ConstraintTreeNode const *>::setCapacity(int);

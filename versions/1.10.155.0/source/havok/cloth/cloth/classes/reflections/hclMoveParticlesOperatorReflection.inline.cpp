// The inline functions and templates of headers that the original's compiler wrote out for hclMoveParticlesOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclMoveParticlesOperator;

#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclMoveParticlesOperator::VertexParticlePair>(hclMoveParticlesOperator::VertexParticlePair *, int, hkTrait::TraitBool<0>);
template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::~hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>();
template hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::~hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>();
template void hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::clear();
template void hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::getCapacity() const;

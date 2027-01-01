// The inline functions and templates of headers that the original's compiler wrote out for hclMoveParticlesOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>();
template hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>();
template hclMoveParticlesOperator::VertexParticlePair const & hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::operator[](int) const;
template int hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::getSize() const;

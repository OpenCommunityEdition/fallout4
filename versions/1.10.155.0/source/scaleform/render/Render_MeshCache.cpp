#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_meshcache.local.h"

namespace Scaleform { namespace Render {

MeshStagingBuffer *MeshVertexOutput::getStagingBuffer() {
    return &pCache->StagingBuffer;
}

void MeshVertexOutput::setResult(MeshCache::MeshResult::ResultType aeResultType) {
    Result.Value = aeResultType;
}

MeshStagingBuffer::~MeshStagingBuffer() {
    Reset();
}

ComplexMeshVertexOutput::ComplexMeshVertexOutput(ComplexMesh *apComplexMesh, MeshCache *apMeshCache, HAL *apHAL, bool abValue) : pMesh(apComplexMesh), pCache(apMeshCache), pHAL(apHAL), WaitForCache(abValue), AllocState(MeshCache::Alloc_StateError) {}

}}  // namespace Scaleform::Render

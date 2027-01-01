#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_meshcache.local.h"

namespace Scaleform { namespace Render {

void MeshCacheItem::NotifyMeshRelease(MeshBase *apMeshBase) {
    pCacheList->GetCache()->Evict(this, 0, apMeshBase);
}

MeshUseStatus MeshCacheItem::GetUseStatus() const {
    return pCacheList->GetCache()->GetItemUseStatus(this);
}

const MeshCache::MeshResult &MeshVertexOutput::GetResult() const {
    return Result;
}

void MeshVertexOutput::EndOutput() {
    if ((Result.Value & 1) != 0)
        pCache->PostUpdateMesh(BatchData);
}

MeshStagingBuffer *MeshVertexOutput::getStagingBuffer() {
    return &pCache->StagingBuffer;
}

void MeshVertexOutput::setResult(MeshCache::MeshResult::ResultType aeResultType) {
    Result.Value = aeResultType;
}

MeshStagingBuffer::~MeshStagingBuffer() {
    Reset();
}

ComplexMeshVertexOutput::ComplexMeshVertexOutput(ComplexMesh *apComplexMesh, MeshCache *apMeshCache, HAL *apHAL, bool abValue) :
                                                 pMesh(apComplexMesh), pCache(apMeshCache), pHAL(apHAL), WaitForCache(abValue),
                                                 AllocState(MeshCache::Alloc_StateError) {}

MeshCache::AllocResult ComplexMeshVertexOutput::GetResult() const {
    return AllocState;
}

}}  // namespace Scaleform::Render

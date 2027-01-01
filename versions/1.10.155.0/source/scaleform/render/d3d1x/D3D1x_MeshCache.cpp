#include <d3d11.h>
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"
#include "scaleform/render/d3d1x/d3d1x_shader.h"
#include "scaleform/render/render_meshcacheconfig.h"

namespace Scaleform { namespace Render { namespace D3D1x {

void MeshCache::adjustMeshCacheParams(MeshCacheParams *apMeshCacheParams) {
    apMeshCacheParams->VBLockEvictSizeLimit = 0x40000;
    unsigned int uiValue = apMeshCacheParams->MaxBatchInstances < 24 ? apMeshCacheParams->MaxBatchInstances : 24;
    apMeshCacheParams->MaxBatchInstances = uiValue < 1 ? 1 : uiValue;
    if (apMeshCacheParams->MaxVerticesSizeInBatch + static_cast<unsigned __int64>(apMeshCacheParams->MaxIndicesInBatch) * 2 + (apMeshCacheParams->MaxVerticesSizeInBatch + static_cast<unsigned __int64>(apMeshCacheParams->MaxIndicesInBatch) * 2) > apMeshCacheParams->StagingBufferSize)
        apMeshCacheParams->StagingBufferSize =
            apMeshCacheParams->MaxVerticesSizeInBatch + static_cast<unsigned __int64>(apMeshCacheParams->MaxIndicesInBatch) * 2 + (apMeshCacheParams->MaxVerticesSizeInBatch + static_cast<unsigned __int64>(apMeshCacheParams->MaxIndicesInBatch) * 2);
    if (!pShaderManager->HasInstancingSupport())
        apMeshCacheParams->InstancingThreshold = 0;
}

void MeshCache::BeginFrame() {}

bool MeshCache::createStaticVertexBuffers(ID3D11Device *apID3D11Device) {
    return createMaskEraseBatchVertexBuffer(apID3D11Device);
}

}}}  // namespace Scaleform::Render::D3D1x

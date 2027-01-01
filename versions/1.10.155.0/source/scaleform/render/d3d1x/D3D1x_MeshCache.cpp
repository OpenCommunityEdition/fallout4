#include <d3d11.h>
#include "scaleform/render/d3d1x/d3d1x_meshcache.h"

namespace Scaleform { namespace Render { namespace D3D1x {

void MeshCache::BeginFrame() {}

bool MeshCache::createStaticVertexBuffers(ID3D11Device *apID3D11Device) {
    return createMaskEraseBatchVertexBuffer(apID3D11Device);
}

}}}  // namespace Scaleform::Render::D3D1x

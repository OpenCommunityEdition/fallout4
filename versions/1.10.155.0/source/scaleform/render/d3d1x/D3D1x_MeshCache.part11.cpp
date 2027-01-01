#include "f4_common.h"
#include <malloc.h>
#include <d3d11.h>

// @f4 0x142339a20
// Scaleform::Render::D3D1x::MeshCache::createMaskEraseBatchVertexBuffer   d3d1x_meshcache.cpp:327
namespace f4m_142339a30 {
namespace Scaleform {
namespace Render {

struct VertexXY16fAlpha {
    float x;
    float y;
    uint8_t alpha[4];
};

class MeshCache {
protected:
    template <class Vertex>
    static void fillMaskEraseVertexBuffer(Vertex* vertices, unsigned batchCount)
    {
        Vertex* quad = vertices;
        for (unsigned batch = 0; batch < batchCount; ++batch, quad += 6) {
            const unsigned first = batch * 6;
            for (uint8_t corner = 0; corner < 6; ++corner) {
                Vertex& vertex = vertices[first + corner];
                vertex.alpha[0] = static_cast<uint8_t>(batch);
                vertex.alpha[1] = static_cast<uint8_t>(batch);
                vertex.alpha[2] = static_cast<uint8_t>(batch);
                vertex.alpha[3] = static_cast<uint8_t>(batch);
            }
            quad[0].x = 0.0f;
            quad[0].y = 1.0f;
            quad[1].x = quad[1].y = 0.0f;
            quad[2].x = 1.0f;
            quad[2].y = 0.0f;
            quad[3].x = 0.0f;
            quad[3].y = 1.0f;
            quad[4].x = 1.0f;
            quad[4].y = 0.0f;
            quad[5].x = 1.0f;
            quad[5].y = 1.0f;
        }
    }
};

namespace D3D1x {

class MeshCache : public Render::MeshCache {
    bool createMaskEraseBatchVertexBuffer(ID3D11Device* device);

    uint8_t cacheState[0x218];
    ID3D11Buffer* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x142339a30
bool MeshCache::createMaskEraseBatchVertexBuffer(ID3D11Device* device)
{
    const unsigned batchCount = 24;
    VertexXY16fAlpha vertices[batchCount * 6];
    D3D11_BUFFER_DESC desc = {sizeof(vertices), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0};
    fillMaskEraseVertexBuffer(vertices, batchCount);

    D3D11_SUBRESOURCE_DATA data = {vertices, 0, 0};
    return SUCCEEDED(device->CreateBuffer(&desc, &data, &pMaskEraseBatchVertexBuffer));
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142339a30

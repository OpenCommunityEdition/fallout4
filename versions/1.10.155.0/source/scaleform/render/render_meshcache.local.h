#pragma once
#include "scaleform/render/render_meshcache.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class ComplexMesh; class HAL; class Mesh; class MeshCacheItem; class MeshStagingBuffer; struct VertexFormat; template <class T> class Matrix2x4; }}

namespace Scaleform {

namespace Render {

class MeshVertexOutput : public Scaleform::Render::VertexOutput {
public:
    MeshVertexOutput(Scaleform::Render::Mesh *, Scaleform::Render::MeshCache *, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat *, bool);
    const Scaleform::Render::MeshCache::MeshResult & GetResult() const;
    virtual bool BeginOutput(const Scaleform::Render::VertexOutput::Fill *, unsigned int, const Scaleform::Render::Matrix2x4<float> &);
    virtual void EndOutput();
    virtual void SetVertices(unsigned int, unsigned int, void *, unsigned int);
    virtual void SetIndices(unsigned int, unsigned int, unsigned short *, unsigned int);
private:
    Scaleform::Render::MeshStagingBuffer * getStagingBuffer();
    unsigned char * getStagingBufferDest();
    void setResult(Scaleform::Render::MeshCache::MeshResult::ResultType);
    Scaleform::Render::MeshCache * pCache;  // 0x8
    bool WaitForCache;  // 0x10
    Scaleform::Render::Mesh * pMesh;  // 0x18
    const Scaleform::Render::VertexFormat * pSourceFormat;  // 0x20
    const Scaleform::Render::VertexFormat * pSingleFormat;  // 0x28
    const Scaleform::Render::VertexFormat * pBatchFormat;  // 0x30
    Scaleform::Render::MeshCache::MeshResult Result;  // 0x38
    unsigned char * pVertexDataStart;  // 0x40
    unsigned short * pIndexDataStart;  // 0x48
    Scaleform::Render::MeshCacheItem * BatchData;  // 0x50
};

class ComplexMeshVertexOutput : public Scaleform::Render::VertexOutput {
public:
    ComplexMeshVertexOutput(Scaleform::Render::ComplexMesh *, Scaleform::Render::MeshCache *, Scaleform::Render::HAL *, bool);
    Scaleform::Render::MeshCache::AllocResult GetResult() const;
    virtual bool BeginOutput(const Scaleform::Render::VertexOutput::Fill *, unsigned int, const Scaleform::Render::Matrix2x4<float> &);
    virtual void EndOutput();
    virtual void SetVertices(unsigned int, unsigned int, void *, unsigned int);
    virtual void SetIndices(unsigned int, unsigned int, unsigned short *, unsigned int);
private:
    Scaleform::Render::ComplexMesh * pMesh;  // 0x8
    Scaleform::Render::MeshCache * pCache;  // 0x10
    Scaleform::Render::HAL * pHAL;  // 0x18
    bool WaitForCache;  // 0x20
    const Scaleform::Render::VertexOutput::Fill * pFills;  // 0x28
    Scaleform::Render::MeshCache::AllocResult AllocState;  // 0x30
    unsigned char * pVertexDataStart;  // 0x38
    unsigned short * pIndexDataStart;  // 0x40
};

}  // namespace Render

}  // namespace Scaleform

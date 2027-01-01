#pragma once
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_queue.h"

namespace Scaleform { namespace Render { class HAL; class MeshCache; class Primitive; class PrimitiveBatch; class PrimitiveEmitBuffer; struct VertexFormat; }}

namespace Scaleform {

namespace Render {

class PrimitivePrepareBuffer : public Scaleform::Render::RQPrepareBuffer {
public:
    enum ProcessorState {
        PS_Loop,
        PS_NeedCache,
    };
    void StartPrimitive(void *, Scaleform::Render::Primitive *, Scaleform::Render::PrimitiveEmitBuffer *, Scaleform::Render::HAL *, Scaleform::Render::MeshCache *);
    Scaleform::Render::RenderQueueItem::QIPrepareResult ProcessPrimitive(bool);
private:
    PrimitivePrepareBuffer();
    Scaleform::Render::Primitive * getPrimitive() const { return pPrimitive; }
    Scaleform::Render::MeshCache * getCache() const;
    bool batchConvertBegin();
    void batchConvertStep();
    bool attemptMergeBatches(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *, unsigned int &, unsigned int &);
    void patchEmitDrawStartIfEq(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::PrimitiveBatch *);
    Scaleform::Render::PrimitiveEmitBuffer * pEmitBuffer;  // 0x8
    Scaleform::Render::HAL * pHal;  // 0x10
    Scaleform::Render::MeshCache * pCache;  // 0x18
    Scaleform::Render::Primitive * pPrimitive;  // 0x20
    unsigned int MaximumBatchCount;  // 0x28
    const Scaleform::Render::VertexFormat * pSourceVFormat;  // 0x30
    const Scaleform::Render::VertexFormat * pSingleVFormat;  // 0x38
    const Scaleform::Render::VertexFormat * pBatchVFormat;  // 0x40
    const Scaleform::Render::VertexFormat * pInstancedVFormat;  // 0x48
    Scaleform::Render::PrimitivePrepareBuffer::ProcessorState State;  // 0x50
    Scaleform::Render::PrimitiveBatch * pPrepare;  // 0x58
    Scaleform::Render::PrimitiveBatch * pPrepareTail;  // 0x60
    Scaleform::Render::PrimitiveBatch * pConvert;  // 0x68
    bool Converting;  // 0x70
};

class PrimitiveEmitBuffer : public Scaleform::Render::RQEmitBuffer {
    PrimitiveEmitBuffer();
public:
    void StartEmitting(void *, Scaleform::Render::PrimitiveBatch *);
private:
    Scaleform::Render::PrimitiveBatch * pDraw;  // 0x8
};

}  // namespace Render

}  // namespace Scaleform

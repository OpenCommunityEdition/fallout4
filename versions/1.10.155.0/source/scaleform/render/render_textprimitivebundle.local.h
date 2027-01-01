#pragma once
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_primitiveprocessor.h"
#include "scaleform/render/render_queue.h"

namespace Scaleform { namespace Render { class BundleEntry; class BundleIterator; class HAL; class MeshCache; class Renderer2DImpl; class SKI_TextPrimitive; class TextEmitBuffer; class TextPrepareBuffer; class TextPrimitiveBundle; class TreeCacheRoot; class TreeCacheText; }}

namespace Scaleform {

namespace Render {

class TextPrepareBuffer : public Scaleform::Render::RQPrepareBuffer {
public:
    void StartPrimitive(Scaleform::Render::RenderQueueItem &, Scaleform::Render::TextPrimitiveBundle *, Scaleform::Render::TreeCacheText *, Scaleform::Render::TextEmitBuffer *, Scaleform::Render::HAL *);
    Scaleform::Render::RenderQueueItem::QIPrepareResult ProcessPrimitive(bool);
private:
    TextPrepareBuffer();
    void addTextFieldLayers(bool);
    Scaleform::Render::TextEmitBuffer * pEmitBuffer;  // 0x8
    Scaleform::Render::HAL * pHal;  // 0x10
    Scaleform::Render::MeshCache * pCache;  // 0x18
    Scaleform::Render::TextPrimitiveBundle * pBundle;  // 0x20
    unsigned __int64 ProcessingLayer;  // 0x28
    bool LayersPinned;  // 0x30
    bool LayersFinished;  // 0x31
    Scaleform::Render::TreeCacheText * pRemainingTextFields;  // 0x38
    Scaleform::Render::PrimitivePrepareBuffer PPBuffer;  // 0x40
};

class TextEmitBuffer : public Scaleform::Render::RQEmitBuffer {
public:
    enum MaskStatusType {
        Mask_NotInUse,
        Mask_Submitting,
        Mask_InUse,
    };
    void StartEmitting(void *, Scaleform::Render::TextPrimitiveBundle *);
    void EndEmitting();
    void EmitPrimitive(Scaleform::Render::TextPrepareBuffer *, Scaleform::Render::HAL *);
private:
    TextEmitBuffer();
    Scaleform::Render::TextPrimitiveBundle * pBundle;  // 0x8
    unsigned __int64 EmitLayer;  // 0x10
    Scaleform::Render::TextEmitBuffer::MaskStatusType MaskStatus;  // 0x18
    Scaleform::Render::PrimitiveEmitBuffer PEBuffer;  // 0x20
};

class SKI_TextPrimitive : public Scaleform::Render::SortKeyInterface {
public:
    SKI_TextPrimitive();
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_TextPrimitive Instance;
    static Scaleform::Render::SKI_TextPrimitive Instance3D;
};

}  // namespace Render

}  // namespace Scaleform

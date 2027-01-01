#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class BundleEntry; class HAL; class MaskPrimitive; class Mesh; class PrimitiveFill; class RenderQueueProcessor; class TextMeshProvider; class TextPrepareBuffer; class TreeCacheText; struct TextLayerPrimitive; }}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl { class HMatrix; }}}

namespace Scaleform {

namespace Render {

struct TextLayerPrimitive : public Scaleform::Render::Primitive {
    TextLayerPrimitive(Scaleform::Render::HAL *apHAL, Scaleform::Render::TextLayerType aeTextLayerType, Scaleform::Render::PrimitiveFill *apPrimitiveFill) :
        Scaleform::Render::Primitive(apHAL, apPrimitiveFill),
        Type(aeTextLayerType) {
    }
    bool AddEntry(Scaleform::Render::BundleEntry *, Scaleform::Render::Mesh *, const Scaleform::Render::MatrixPoolImpl::HMatrix &);
    bool RemoveEntry(Scaleform::Render::BundleEntry *);
    void PinEntryBatches();
    void UnpinEntryBatches();
    void ShuffleAndMergeVirtualBatches();
    Scaleform::Render::TextLayerType Type;  // 0x60
    Scaleform::ArrayLH<Scaleform::Render::BundleEntry *, 2, Scaleform::ArrayDefaultPolicy> Entries;  // 0x68
};

class TextPrimitiveBundle : public Scaleform::Render::Bundle, public Scaleform::Render::RenderQueueItem::Interface {
public:
    TextPrimitiveBundle();
    virtual ~TextPrimitiveBundle();
    void Draw(Scaleform::Render::HAL *);
    virtual void UpdateMesh(Scaleform::Render::BundleEntry *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    void startPrimitive(Scaleform::Render::RenderQueueItem &, Scaleform::Render::TextPrepareBuffer *, Scaleform::Render::RenderQueueProcessor &);
    bool addAndPinBatchLayers(Scaleform::Render::TreeCacheText *, Scaleform::Render::TextMeshProvider *);
    void clearBatchLayers();
    void pinLayerBatches();
    void unpinLayerBatches();
    void removeEntryFromLayers(Scaleform::Render::BundleEntry *);
    Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Ptr<Scaleform::Render::TextLayerPrimitive>, 2> Layers;  // 0x40
    Scaleform::Ptr<Scaleform::Render::MaskPrimitive> pMaskPrimitive;  // 0x58
};

}  // namespace Render

}  // namespace Scaleform

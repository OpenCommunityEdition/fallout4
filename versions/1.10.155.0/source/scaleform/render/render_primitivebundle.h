#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_matrixpool.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class BundleEntry; class ComplexMesh; class FilterSet; class HAL; class RenderQueueProcessor; class Renderer2DImpl; class SortKey; class TreeCacheRoot; template <class T> class Matrix3x4Ref; template <class T> class Matrix4x4Ref; }}

namespace Scaleform {

namespace Render {

class DrawableBundle : public Scaleform::Render::Bundle {
public:
    DrawableBundle(Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *);
    Scaleform::Render::HAL * GetHAL() const;
    Scaleform::Render::Renderer2DImpl * GetRenderer() const;
    virtual void UpdateMesh(Scaleform::Render::BundleEntry *) = 0;
protected:
    Scaleform::Render::TreeCacheRoot * pRoot;  // 0x38
    Scaleform::Render::Renderer2DImpl * pRenderer2D;  // 0x40
};

class PrimitiveBundle : public Scaleform::Render::DrawableBundle {
public:
    PrimitiveBundle(Scaleform::Render::TreeCacheRoot *, const Scaleform::Render::SortKey &, Scaleform::Render::Renderer2DImpl *);
    void Draw();
    virtual void UpdateMesh(Scaleform::Render::BundleEntry *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    void CheckMatrixConsistency();
    Scaleform::Render::Primitive Prim;  // 0x48
};

class ComplexPrimitiveBundle : public Scaleform::Render::Bundle, public Scaleform::Render::RenderQueueItem::Interface {
public:
    struct InstanceEntry {
        Scaleform::Render::MatrixPoolImpl::HMatrix M;  // 0x0
        Scaleform::Ptr<Scaleform::Render::ComplexMesh> pMesh;  // 0x8
    };
    ComplexPrimitiveBundle();
    virtual ~ComplexPrimitiveBundle();
    void Draw(Scaleform::Render::HAL *);
    virtual void UpdateMesh(Scaleform::Render::BundleEntry *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    virtual Scaleform::Render::RenderQueueItem::QIPrepareResult Prepare(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &, bool);
    virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
private:
    unsigned __int64 countConsecutiveMeshesAtIndex(unsigned __int64) const;
    Scaleform::ArrayLH<Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry, 2, Scaleform::ArrayDefaultPolicy> Instances;  // 0x40
};

class MaskBundle : public Scaleform::Render::Bundle {
public:
    MaskBundle();
    void Draw(Scaleform::Render::HAL *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    Scaleform::Render::MaskPrimitive Prim;  // 0x38
};

class FilterBundle : public Scaleform::Render::Bundle {
public:
    FilterBundle(Scaleform::Render::FilterSet *, bool);
    void Draw(Scaleform::Render::HAL *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    Scaleform::Render::FilterPrimitive Prim;  // 0x38
};

class BlendModeBundle : public Scaleform::Render::Bundle {
public:
    BlendModeBundle(Scaleform::Render::BlendMode, bool);
    void Draw(Scaleform::Render::HAL *);
    virtual void InsertEntry(unsigned __int64, Scaleform::Render::BundleEntry *);
    virtual void RemoveEntries(unsigned __int64, unsigned __int64);
    Scaleform::Render::BlendPrimitive Prim;  // 0x38
};

class ViewMatrix3DBundle : public Scaleform::Render::Bundle {
public:
    ViewMatrix3DBundle(Scaleform::Render::Matrix3x4Ref<float> *);
    void Draw(Scaleform::Render::HAL *);
    Scaleform::Render::ViewMatrix3DPrimitive Prim;  // 0x40
};

class ProjectionMatrix3DBundle : public Scaleform::Render::Bundle {
public:
    ProjectionMatrix3DBundle(Scaleform::Render::Matrix4x4Ref<float> *);
    void Draw(Scaleform::Render::HAL *);
    Scaleform::Render::ProjectionMatrix3DPrimitive Prim;  // 0x40
};

class UserDataBundle : public Scaleform::Render::Bundle {
public:
    UserDataBundle(Scaleform::Render::UserDataState::Data *);
    void Draw(Scaleform::Render::HAL *);
    Scaleform::Render::UserDataPrimitive Prim;  // 0x38
};

}  // namespace Render

}  // namespace Scaleform

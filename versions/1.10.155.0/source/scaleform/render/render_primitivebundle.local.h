#pragma once
#include "scaleform/render/render_bundle.h"
#include "scaleform/render/render_primitive.h"

namespace Scaleform { namespace Render { class BundleEntry; class BundleIterator; class RenderQueueProcessor; class Renderer2DImpl; class SKI_BlendMode; class SKI_ComplexPrimitive; class SKI_Filter; class SKI_MaskEnd; class SKI_MaskStart; class SKI_Primitive; class SKI_ProjectionMatrix3D; class SKI_UserData; class SKI_ViewMatrix3D; class SortKey; class TreeCacheRoot; }}

namespace Scaleform {

namespace Render {

class SKI_Primitive : public Scaleform::Render::SortKeyInterface_RefCountImpl {
public:
    SKI_Primitive();
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_Primitive Instance;
    static Scaleform::Render::SKI_Primitive Instance3D;
};

class SKI_ComplexPrimitive : public Scaleform::Render::SortKeyInterface {
public:
    SKI_ComplexPrimitive();
    virtual void AddRef(void *);
    virtual void Release(void *);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_ComplexPrimitive Instance;
    static Scaleform::Render::SKI_ComplexPrimitive Instance3D;
};

class SKI_MaskStart : public Scaleform::Render::SortKeyInterface {
public:
    SKI_MaskStart(Scaleform::Render::SortKeyType, unsigned int);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_MaskStart Combinable_Instance;
};

class SKI_MaskEnd : public Scaleform::Render::SortKeyInterface {
public:
    class RQII_EndMask : public Scaleform::Render::RenderQueueItem::Interface {
    public:
        virtual void EmitToHAL(Scaleform::Render::RenderQueueItem &, Scaleform::Render::RenderQueueProcessor &);
    };
    SKI_MaskEnd(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_MaskEnd::RQII_EndMask RQII_Instance;
    static Scaleform::Render::SKI_MaskEnd Instance;
};

class SKI_BlendMode : public Scaleform::Render::SortKeyInterface {
public:
    SKI_BlendMode(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_BlendMode Start_Instance;
    static Scaleform::Render::SKI_BlendMode StartCacheable_Instance;
    static Scaleform::Render::SKI_BlendMode End_Instance;
};

class SKI_Filter : public Scaleform::Render::SortKeyInterface_RefCountImpl {
public:
    SKI_Filter(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_Filter Start_Instance;
    static Scaleform::Render::SKI_Filter End_Instance;
};

class SKI_ViewMatrix3D : public Scaleform::Render::SortKeyInterface {
public:
    SKI_ViewMatrix3D(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_ViewMatrix3D Start_Instance;
    static Scaleform::Render::SKI_ViewMatrix3D End_Instance;
};

class SKI_ProjectionMatrix3D : public Scaleform::Render::SortKeyInterface {
public:
    SKI_ProjectionMatrix3D(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_ProjectionMatrix3D Start_Instance;
    static Scaleform::Render::SKI_ProjectionMatrix3D End_Instance;
};

class SKI_UserData : public Scaleform::Render::SortKeyInterface_RefCountImpl {
public:
    virtual bool AcceptMatch(void *, void *);
    SKI_UserData(Scaleform::Render::SortKeyType, unsigned int);
    virtual Scaleform::Render::SortKeyTransition GetRangeTransition(void *, const Scaleform::Render::SortKey &);
    virtual bool UpdateBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::TreeCacheRoot *, Scaleform::Render::Renderer2DImpl *, const Scaleform::Render::BundleIterator &);
    virtual void DrawBundleEntry(void *, Scaleform::Render::BundleEntry *, Scaleform::Render::Renderer2DImpl *);
    static Scaleform::Render::SKI_UserData Start_Instance;
    static Scaleform::Render::SKI_UserData End_Instance;
};

}  // namespace Render

}  // namespace Scaleform

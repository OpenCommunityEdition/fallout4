#pragma once
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class ConstShapeWithStyles; class DisplayObjectBase; class LoadProcess; class ResourceBinding; struct TagInfo; }}
namespace Scaleform { namespace Render { class ShapeDataInterface; class ShapeMeshProvider; struct FillStyleType; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class MorphCharacterDef : public Scaleform::GFx::ShapeBaseCharacterDef {
public:
    MorphCharacterDef();
    virtual ~MorphCharacterDef();
    void Read(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &, bool);
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float) const;
    virtual Scaleform::Render::Rect<float> GetRectBoundsLocal(float morphRatio) const { return GetBoundsLocal(morphRatio); }
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    virtual unsigned long ComputeGeometryHash() const { return 0; }
    virtual bool IsEqualGeometry(const Scaleform::GFx::ShapeBaseCharacterDef &) const;
    virtual Scaleform::Render::ShapeDataInterface * GetShape() { return pShape1.GetPtr(); }
    virtual Scaleform::Ptr<Scaleform::Render::ShapeMeshProvider> BindResourcesInStyles(const Scaleform::GFx::ResourceBinding &) const;
    virtual bool NeedsResolving() const { return (pShape1->GetFlags() & 4) != 0 || (pShape2->GetFlags() & 4) != 0; }
private:
    void ReadMorphFillStyle(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType, Scaleform::Render::FillStyleType &, Scaleform::Render::FillStyleType &, bool *);
    Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles> pShape1;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::ConstShapeWithStyles> pShape2;  // 0x30
};

}  // namespace GFx

}  // namespace Scaleform

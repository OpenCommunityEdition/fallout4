#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { namespace Render { struct FillStyleType; struct MorphShapeData; struct StrokeStyleType; }}

namespace Scaleform {

namespace Render {

class MorphInterpolator : public Scaleform::Render::ShapeDataInterface {
public:
    MorphInterpolator(Scaleform::Render::ShapeDataInterface *, Scaleform::Render::MorphShapeData *, float, const Scaleform::Render::ShapePosInfo &);
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual unsigned int GetStartingPos() const;
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
    virtual void SkipPathData(Scaleform::Render::ShapePosInfo *) const;
    virtual void Rewind() const;
private:
    Scaleform::Ptr<Scaleform::Render::ShapeDataInterface> pShapeData;  // 0x10
    Scaleform::Ptr<Scaleform::Render::MorphShapeData> pMorphData;  // 0x18
    float MorphRatio;  // 0x20
    Scaleform::Render::ShapePosInfo Pos2;  // 0x24
    Scaleform::Render::ShapePosInfo Pos2s;  // 0x5c
};

}  // namespace Render

}  // namespace Scaleform

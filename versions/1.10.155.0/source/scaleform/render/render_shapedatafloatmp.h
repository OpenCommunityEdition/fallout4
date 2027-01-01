#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_shapemeshprovider.h"

namespace Scaleform { namespace Render { class ShapeDataFloat; struct FillStyleType; struct StrokeStyleType; }}

namespace Scaleform {

namespace Render {

class ShapeDataFloatMP : public Scaleform::Render::ShapeMeshProvider {
public:
    ShapeDataFloatMP();
    void Clear();
    unsigned int AddFillStyle(const Scaleform::Render::FillStyleType &);
    unsigned int AddStrokeStyle(float, unsigned int, float, unsigned long);
    unsigned int AddStrokeStyle(const Scaleform::Render::StrokeStyleType &);
    void StartLayer();
    void StartPath(unsigned int, unsigned int, unsigned int);
    void MoveTo(float, float);
    void LineTo(float, float);
    void QuadTo(float, float, float, float);
    void CubicTo(float, float, float, float, float, float);
    void RectanglePath(float, float, float, float);
    void ClosePath();
    void EndPath();
    void EndShape();
    void CountLayers();
    unsigned int GetFillStyleCount() const;
    unsigned int GetStrokeStyleCount() const;
    void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
private:
    Scaleform::Ptr<Scaleform::Render::ShapeDataFloat> pData;  // 0x88
};

}  // namespace Render

}  // namespace Scaleform

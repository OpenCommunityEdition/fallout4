#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; template <class T> class ShapeDataFloatTempl; }}

namespace Scaleform {

namespace Render {

template <class T>
class ShapeDataFloatTempl : public Scaleform::Render::ShapeDataInterface {
public:
    enum DataStatus {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape,
    };
    enum DataTags {
        Tag_NewLayer,
        Tag_NewPath,
        Tag_MoveTo,
        Tag_LineTo,
        Tag_QuadTo,
        Tag_CubicTo,
        Tag_EndPath,
        Tag_EndShape,
    };
    ShapeDataFloatTempl(T *, unsigned int);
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
    void ClosePath();
    void EndPath();
    void EndShape();
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual unsigned int GetStartingPos() const;
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
    float GetLastX() const;
    float GetLastY() const;
private:
    typename Scaleform::Render::ShapeDataFloatTempl<T>::DataStatus Status;
    Scaleform::ArrayLH<Scaleform::Render::FillStyleType, 2, Scaleform::ArrayDefaultPolicy> Fills;
    Scaleform::ArrayLH<Scaleform::Render::StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> Strokes;
    T * Data;
    unsigned int StartingPos;
    float StartX;
    float StartY;
    float LastX;
    float LastY;
};

class ShapeDataFloat : public Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > BaseType;
    ShapeDataFloat();
private:
    Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Container;  // 0x68
};

}  // namespace Render

}  // namespace Scaleform

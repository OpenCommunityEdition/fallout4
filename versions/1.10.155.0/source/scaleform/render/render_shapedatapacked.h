#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_pathdatapacker.h"
#include "scaleform/render/render_shapedatadefs.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { struct FillStyleType; struct ShapePosInfo; struct StrokeStyleType; }}

namespace Scaleform {

namespace Render {

template <class T>
class ShapeDataPackedDecoder {
public:
    ShapeDataPackedDecoder(const T *, float);
    Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
private:
    Scaleform::Render::PathDataDecoder<T> Decoder;
    float OneOverMultiplier;
};

template <class T>
class ShapeDataPackedEncoder {
public:
    ShapeDataPackedEncoder(T *, float);
    void StartPath(Scaleform::Render::ShapePosInfo *, Scaleform::Render::ShapePathType, unsigned int, unsigned int, unsigned int, float, float);
    void LineTo(Scaleform::Render::ShapePosInfo *, float, float);
    void QuadTo(Scaleform::Render::ShapePosInfo *, float, float, float, float);
    void ClosePath(Scaleform::Render::ShapePosInfo *);
    void EndPath();
    void EndShape();
private:
    Scaleform::Render::PathDataEncoder<T> Encoder;
    float Multiplier;
};

template <class T>
class ShapeDataPacked : public Scaleform::Render::ShapeDataInterface {
public:
    ShapeDataPacked(T *, unsigned int, float);
    unsigned int AddFillStyle(const Scaleform::Render::FillStyleType &);
    unsigned int AddStrokeStyle(const Scaleform::Render::StrokeStyleType &);
    void UpdateFillStyle(unsigned int, const Scaleform::Render::FillStyleType &);
    void UpdateStrokeStyle(unsigned int, const Scaleform::Render::StrokeStyleType &);
    void StartPath(Scaleform::Render::ShapePosInfo *, Scaleform::Render::ShapePathType, unsigned int, unsigned int, unsigned int, float, float);
    void LineTo(Scaleform::Render::ShapePosInfo *, float, float);
    void QuadTo(Scaleform::Render::ShapePosInfo *, float, float, float, float);
    void ClosePath(Scaleform::Render::ShapePosInfo *);
    void EndPath();
    void EndShape();
    virtual bool IsEmpty() const;
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int, Scaleform::Render::FillStyleType *) const;
    virtual void GetStrokeStyle(unsigned int, Scaleform::Render::StrokeStyleType *) const;
    virtual unsigned int GetStartingPos() const;
    virtual Scaleform::Render::ShapePathType ReadPathInfo(Scaleform::Render::ShapePosInfo *, float *, unsigned int *) const;
    virtual Scaleform::Render::PathEdgeType ReadEdge(Scaleform::Render::ShapePosInfo *, float *) const;
private:
    T * pContainer;
    Scaleform::Render::ShapeDataPackedDecoder<T> Decoder;
    unsigned int StartingPos;
    float Multiplier;
    Scaleform::ArrayLH<Scaleform::Render::FillStyleType, 2, Scaleform::ArrayDefaultPolicy> FillStyles;
    Scaleform::ArrayLH<Scaleform::Render::StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> StrokeStyles;
};

}  // namespace Render

}  // namespace Scaleform
